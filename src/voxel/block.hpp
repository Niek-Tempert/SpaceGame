#pragma once

#include <common/types.h>

enum class BlockType {
	Air = 0,
	Wool = 1
};

struct Block {
	BlockType type;
	void* user;
};
