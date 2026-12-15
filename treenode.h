#pragma once

#include <array>
#include <cstdint>
#include <list>
#include <span>

#include "body.h"


class TreeNode
{
	enum NodeType : uint8_t
	{
		EMPTY = 0,
		BODY,
		PARENT
	};

	dvec3 position_; // position of quadrant (center)
	double size_; // size of quadrant (length of edge)

	dvec3 center_of_mass_;
	double total_mass_;

	NodeType node_type_;
	union {
		Body *body;
		TreeNode *children[8];
	} node_value_;

public:
	// constructs a tree node with the given position and size
	TreeNode(dvec3 pos = {0, 0, 0}, double size = 0);
	// constructs a tree node and adds all bodies in the given span to the tree
	TreeNode(dvec3 pos, double size, std::span<Body> bodies);

	// resets the node to its initial state
	void reset();
	// recursively inserts a body into the tree
	void add(Body *body);

	// returns a vector representing the gravitational force that this group of bodies exerts on b
	dvec3 calculate_force(const Body &b, double approximation) const;

private:
	enum Quadrant : size_t
	{
		TOP_LEFT_BACK = 0, TOP_RIGHT_BACK,
		BOTTOM_LEFT_BACK, BOTTOM_RIGHT_BACK,

		TOP_LEFT_FRONT, TOP_RIGHT_FRONT,
		BOTTOM_LEFT_FRONT, BOTTOM_RIGHT_FRONT
	};

	// takes a body and quadrant position and returns which sub-quadrant the body is in
	Quadrant determine_quadrant(dvec3 q_pos, double size, dvec3 body_pos) const;

	// initialise child node with the given index
	void init_child(Quadrant child_number);
};


class TreeNodePool
{
	static constexpr size_t chunk_size = 128;
	using node_chunk_t = std::array<TreeNode, chunk_size>;
	std::list<node_chunk_t> node_chunks_;
	std::list<node_chunk_t>::iterator head_;
	size_t head_index_ = 0;

	void _release();
	TreeNode *_get();

	TreeNodePool();
	static TreeNodePool &get_instance();

public:
	static void release();
	static TreeNode *get();
};
