#include "treenode.h"

#include <iterator>
#include <span>

#include <glm/geometric.hpp>

#include "constants.h"


TreeNode::TreeNode(dvec3 pos, double size)
	: position_(pos), size_(size)
{
	reset();
}

TreeNode::TreeNode(dvec3 pos, double size, std::span<Body> bodies)
	: TreeNode(pos, size)
{
	for (auto &b : bodies)
		add(&b);
}

void TreeNode::reset()
{
	node_type_ = EMPTY;
	for (size_t i = 0; i < 8; ++i)
		node_value_.children[i] = nullptr;
	node_value_.body = nullptr;
	total_mass_ = 0;
	center_of_mass_ = dvec3{0};
}

void TreeNode::add(Body *new_body)
{
	if (!new_body->active)
		return;
	// only add body if it is inside the boundary of the tree
	const auto bounds_pos = position_ + size_ * .5;
	const auto bounds_neg = position_ - size_ * .5;
	if (new_body->pos.x > bounds_pos.x || new_body->pos.y > bounds_pos.y || new_body->pos.z > bounds_pos.z ||
		new_body->pos.x < bounds_neg.x || new_body->pos.y < bounds_neg.y || new_body->pos.z < bounds_neg.z)
	{
		new_body->active = false;
		new_body->color = {1, 0, 0};
		return;
	}

	// calculate new mass and center of mass
	// (com * M + pos * m) * (1 / (M + m))
	center_of_mass_ = (center_of_mass_ * total_mass_ + new_body->pos * new_body->mass) * (1.f / (total_mass_ + new_body->mass));
	total_mass_ += new_body->mass;

	if (node_type_ == PARENT) // node is a parent and has child nodes
	{
		// add the new body to the correct child node
		Quadrant child_quadrant = determine_quadrant(position_, size_, new_body->pos);
		init_child(child_quadrant);
		node_value_.children[child_quadrant]->add(new_body);
	}
	else if (node_type_ == BODY) // node has a body
	{
		// move the old body to the correct child node
		Body* old_body = node_value_.body;
		node_value_.body = nullptr;
		Quadrant old_body_quadrant = determine_quadrant(position_, size_, old_body->pos);
		init_child(old_body_quadrant);
		node_value_.children[old_body_quadrant]->add(old_body);

		// add the new body to the correct child node
		Quadrant new_child_quadrant = determine_quadrant(position_, size_, new_body->pos);
		init_child(new_child_quadrant);
		node_value_.children[new_child_quadrant]->add(new_body);

		// change node status
		node_type_ = PARENT;
	}
	else // node_type_ == EMPTY
	{
		node_value_.body = new_body;
		// change node status
		node_type_ = BODY;
	}
}

dvec3 TreeNode::calculate_force(const Body &b, double approximation) const
{
	dvec3 force_vector = {0, 0, 0};
	// return 0-vector if body is compared to itself
	if (node_value_.body == &b)
		return force_vector;

	const auto bounds_pos = position_ + size_ * .5;
	const auto bounds_neg = position_ - size_ * .5;
	const auto center_vec = b.pos - position_;
	const double threshold = size_ * approximation;

	// node is far enough away, or a body node:
	if (((b.pos.x > bounds_pos.x || b.pos.x < bounds_neg.x || // additional collision detection
		  b.pos.y > bounds_pos.y || b.pos.y < bounds_neg.y || // This is redundant if T is
		  b.pos.z > bounds_pos.z || b.pos.z < bounds_neg.z) // bigger than 0.866
		 // optimization: length(v) / s > a <-> dot(v, v) > (a * s)^2
		 && glm::dot(center_vec, center_vec) > threshold * threshold) ||
		node_type_ == BODY)
	{
		const dvec3 com_vec = center_of_mass_ - b.pos;
		// optimization: length(v)^2 <-> dot(v, v)
		const double force = G * total_mass_ * b.mass / glm::dot(com_vec, com_vec);
		force_vector = force * glm::normalize(com_vec);
	}
	// else: node is a parent, and too close. continue recursive calls
	else
	{
		// add force vectors of all children if node has children
		for (const auto *child : node_value_.children)
		{
			if (child != nullptr)
				// add all force vectors of the children together
				force_vector += child->calculate_force(b, approximation);
		}
	}
	// return total force that this subtree exerts on the body
	return force_vector;
}

TreeNode::Quadrant TreeNode::determine_quadrant(dvec3 q_pos, double size, dvec3 body_pos) const
{
	if (body_pos.z <= q_pos.z)
	{
		// back nodes
		if (body_pos.y <= q_pos.y)
		{
			// top back nodes
			if (body_pos.x <= q_pos.x)
				return TOP_LEFT_BACK;
			else
				return TOP_RIGHT_BACK;
		}
		else
		{
			// bottom back nodes
			if (body_pos.x <= q_pos.x)
				return BOTTOM_LEFT_BACK;
			else
				return BOTTOM_RIGHT_BACK;
		}
	}
	else
	{
		// front nodes
		if (body_pos.y <= q_pos.y)
		{
			// top front nodes
			if (body_pos.x <= q_pos.x)
				return TOP_LEFT_FRONT;
			else
				return TOP_RIGHT_FRONT;
		}
		else
		{
			// bottom front nodes
			if (body_pos.x <= q_pos.x)
				return BOTTOM_LEFT_FRONT;
			else
				return BOTTOM_RIGHT_FRONT;
		}
	}
}

void TreeNode::init_child(Quadrant child_number)
{
	assert(child_number >= 0 && child_number < 8);
	if (node_value_.children[child_number] != nullptr)
		return;

	TreeNode *new_node = TreeNodePool::get();
	new_node->reset();
	dvec3 new_pos = position_;
	const double offset = size_ * .25;
	switch (child_number)
	{
	case TOP_LEFT_BACK:
		new_pos += dvec3{-offset, -offset, -offset};
		break;
	case TOP_RIGHT_BACK:
		new_pos += dvec3{+offset, -offset, -offset};
		break;
	case BOTTOM_LEFT_BACK:
		new_pos += dvec3{-offset, +offset, -offset};
		break;
	case BOTTOM_RIGHT_BACK:
		new_pos += dvec3{+offset, +offset, -offset};
		break;
	case TOP_LEFT_FRONT:
		new_pos += dvec3{-offset, -offset, +offset};
		break;
	case TOP_RIGHT_FRONT:
		new_pos += dvec3{+offset, -offset, +offset};
		break;
	case BOTTOM_LEFT_FRONT:
		new_pos += dvec3{-offset, +offset, +offset};
		break;
	case BOTTOM_RIGHT_FRONT:
		new_pos += dvec3{+offset, +offset, +offset};
		break;
	}
	node_value_.children[child_number] = new_node;
	new_node->position_ = new_pos;
	new_node->size_ = size_ * .5f;
}


void TreeNodePool::_release()
{
	head_ = node_chunks_.begin();
	head_index_ = 0;
}

TreeNode *TreeNodePool::_get()
{
	if (head_index_ == chunk_size) [[unlikely]]
	{
		if (head_ == std::prev(node_chunks_.end())) [[unlikely]]
		{
			node_chunks_.push_back(node_chunk_t());
		}
		++head_;
		head_index_ = 0;
	}
	return &head_->at(head_index_++);
}

TreeNodePool::TreeNodePool()
{
	node_chunks_.push_back(node_chunk_t());
	_release();
}

TreeNodePool &TreeNodePool::get_instance()
{
	static TreeNodePool instance_;
	return instance_;
}

void TreeNodePool::release() { get_instance()._release(); }

TreeNode *TreeNodePool::get() { return get_instance()._get(); }
