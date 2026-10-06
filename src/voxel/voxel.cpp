#include "voxel.hpp"

#include <common/math.h>
#include <glm/ext/matrix_transform.hpp>

#include <engine/scene.hpp>
#include "chunk.hpp"

static const Block empty = {
	BlockType::Air,
	NULL
};

enum class Axis {
	None 	= 0,
	X		= 1,
	Y		= 2,
	Z		= 3
};

Voxel::Voxel(const Scene* parent) 
	: CameraProvider(parent) 
	, m_transform(glm::mat4(1.0f)) {
}

Voxel::~Voxel() {
	for (std::pair<const glm::ivec3, Chunk *> &pair : m_chunks) {
		delete pair.second;
	}
}

void Voxel::set(const glm::ivec3 &id, const Block &cell) {
	glm::ivec3 chunkid = id2chunkID(id);
	const glm::uvec3 subid = id2subID(id);

	Chunk* chunk;
	const auto it = m_chunks.find(chunkid);
	if (it != m_chunks.end()) {
		chunk = it->second;
	} 
	else {
		chunk = new Chunk(this);
		m_chunks.insert({ chunkid, chunk });
	}

	chunk->set(subid, cell);
	if (chunk->getCount() == 0) {
		delete chunk;
		m_chunks.erase(chunkid);
	}
}

const Block& Voxel::get(const glm::ivec3 &id) const {
	const glm::ivec3 chunkid = id2chunkID(id);
	const glm::uvec3 subid = id2subID(id);

	const auto it = m_chunks.find(chunkid);
	if (it != m_chunks.end()) {
		return it->second->get(subid);
	}
	
	return empty;
}

// Source: https://lodev.org/cgtutor/raycasting.html
RaycastResult Voxel::raycast(const glm::vec3 &start, const glm::vec3 &direction, f32 max_distance) {
	glm::mat4 voxel_transform = this->m_transform;
	glm::mat4 voxel_transform_inv = glm::inverse(voxel_transform);

	glm::vec3 local_direction = glm::normalize(voxel_transform_inv * glm::vec4 {
		direction.x, 
		direction.y, 
		direction.z, 
		0
	});

	glm::vec3 scale = glm::vec3 {
		glm::length(glm::vec3(voxel_transform[0])),
		glm::length(glm::vec3(voxel_transform[1])),
		glm::length(glm::vec3(voxel_transform[2]))
	};

	// Scale distance from world scale to voxel scale
	max_distance = glm::length(glm::vec3{
		saveDivide(local_direction.x * max_distance, scale.x),
		saveDivide(local_direction.y * max_distance, scale.y),
		saveDivide(local_direction.z * max_distance, scale.z)
	});

	glm::vec3 delta_dist = glm::vec3 {
		glm::abs(1.0f / local_direction.x),
		glm::abs(1.0f / local_direction.y),
		glm::abs(1.0f / local_direction.z)
	};

	glm::ivec3 step = glm::ivec3 {
		local_direction.x < 0 ? -1 : 1,
		local_direction.y < 0 ? -1 : 1,
		local_direction.z < 0 ? -1 : 1
	};

	glm::vec3 voxel_space = voxel_transform_inv * glm::vec4(start.x, start.y, start.z, 1.0f);

	glm::ivec3 map_pos = glm::ivec3 {
		floorToi32(voxel_space.x),
		floorToi32(voxel_space.y),
		floorToi32(voxel_space.z)
	};

	glm::vec3 side_dist = glm::vec3 {
		(local_direction.x < 0.0f ? voxel_space.x - (f32)map_pos.x : (f32)map_pos.x + 1.0f - voxel_space.x) * delta_dist.x,
		(local_direction.y < 0.0f ? voxel_space.y - (f32)map_pos.y : (f32)map_pos.y + 1.0f - voxel_space.y) * delta_dist.y,
		(local_direction.z < 0.0f ? voxel_space.z - (f32)map_pos.z : (f32)map_pos.z + 1.0f - voxel_space.z) * delta_dist.z
	};

	f32 ray_dist = 0;
	Axis side = Axis::None;

	while (ray_dist < max_distance) {
		const Block& cell = get(map_pos);
		if (cell.type != BlockType::Air) {
			// Scale distance from voxel scale to world scale
			ray_dist = glm::length(local_direction * ray_dist * scale);
			
			glm::ivec3 face_dir;
			switch (side) {
				case Axis::X:
					face_dir = { step.x > 0 ? -1 : 1, 0, 0 };
				break;

				case Axis::Y:
					face_dir = { 0, step.y > 0 ? -1 : 1, 0 };
					break;

				case Axis::Z:
					face_dir = { 0, 0, step.z > 0 ? -1 : 1 };
				break;

				default:
					face_dir = { 0, 0, 0 };
				break;
			}

			return RaycastResult {
				true,
				map_pos,
				face_dir,
				ray_dist
			};
		}

		if (side_dist.x < side_dist.y && side_dist.x < side_dist.z) {
			ray_dist = side_dist.x;
			side_dist.x += delta_dist.x;
			map_pos.x += step.x;
			side = Axis::X;
			continue;
		}

		if (side_dist.y < side_dist.x && side_dist.y < side_dist.z) {
			ray_dist = side_dist.y;
			side_dist.y += delta_dist.y;
			map_pos.y += step.y;
			side = Axis::Y;
			continue;
		}

		ray_dist = side_dist.z;
		side_dist.z += delta_dist.z;
		map_pos.z += step.z;
		side = Axis::Z;
		continue;
	}

	return RaycastResult{};
}

void Voxel::update(const CellID &id) {
	const glm::ivec3 chunk_id = id2chunkID(id);
	const glm::uvec3 sub_id = id2subID(id);

	const auto it = m_chunks.find(chunk_id);
	if (it != m_chunks.end()) {
		it->second->getMesher()->update(this, chunk_id);
	}

	glm::ivec3 neighbor_id;
	if (sub_id.x <= 0) {
		neighbor_id = chunk_id;
		--neighbor_id.x;

		const auto it = m_chunks.find(neighbor_id);
		if (it != m_chunks.end()) {
			it->second->getMesher()->update(this, neighbor_id);
		}
	}

	if (sub_id.y <= 0) {
		neighbor_id = chunk_id;
		--neighbor_id.y;

		const auto it = m_chunks.find(neighbor_id);
		if (it != m_chunks.end()) {
			it->second->getMesher()->update(this, neighbor_id);
		}
	}

	if (sub_id.z <= 0) {
		neighbor_id = chunk_id;
		--neighbor_id.z;

		const auto it = m_chunks.find(neighbor_id);
		if (it != m_chunks.end()) {
			it->second->getMesher()->update(this, neighbor_id);
		}
	}

	if (sub_id.x >= Chunk::size.x - 1) {
		neighbor_id = chunk_id;
		++neighbor_id.x;

		const auto it = m_chunks.find(neighbor_id);
		if (it != m_chunks.end()) {
			it->second->getMesher()->update(this, neighbor_id);
		}
	}

	if (sub_id.y >= Chunk::size.y - 1) {
		neighbor_id = chunk_id;
		++neighbor_id.y;

		const auto it = m_chunks.find(neighbor_id);
		if (it != m_chunks.end()) {
			it->second->getMesher()->update(this, neighbor_id);
		}
	}

	if (sub_id.z >= Chunk::size.z - 1) {
		neighbor_id = chunk_id;
		++neighbor_id.z;

		const auto it = m_chunks.find(neighbor_id);
		if (it != m_chunks.end()) {
			it->second->getMesher()->update(this, neighbor_id);
		}
	}
}

glm::ivec3 Voxel::id2chunkID(const glm::ivec3 &id) {
	return glm::ivec3 {
		floorToi32((f64)id.x / Chunk::size.x),
		floorToi32((f64)id.y / Chunk::size.y),
		floorToi32((f64)id.z / Chunk::size.z)
	};
}

glm::uvec3 Voxel::id2subID(const glm::ivec3 &cell_id) {
	return glm::uvec3 {
		(u32)floorMod(cell_id.x, (i32)Chunk::size.x),
		(u32)floorMod(cell_id.y, (i32)Chunk::size.y),
		(u32)floorMod(cell_id.z, (i32)Chunk::size.z)
	};
}

glm::ivec3 Voxel::compoundID(const glm::ivec3 &chunk_id, const glm::uvec3 &sub_id) {
	return glm::ivec3 {
		chunk_id.x * (i32)Chunk::size.x + (i32)sub_id.x,
		chunk_id.y * (i32)Chunk::size.y + (i32)sub_id.y,
		chunk_id.z * (i32)Chunk::size.z + (i32)sub_id.z
	};
}

const std::map<glm::ivec3, Chunk *, ivec3Less> &Voxel::getChunks() const {
	return m_chunks;
}

const glm::mat4 &Voxel::getTransform() const {
	return m_transform;
}

void Voxel::setTransform(const glm::mat4 &transform) {
	m_transform = transform;
}

void Voxel::remesh() {
	for (auto& chunk : m_chunks) {
		chunk.second->getMesher()->update(this, chunk.first);
	}
}

void Voxel::render() const {
	for (auto& chunk : m_chunks) {
		chunk.second->getMesher()->render();
	}
}

bool ivec3Less::operator()(const glm::ivec3 &a, const glm::ivec3 &b) const noexcept {
	if (a.x != b.x) return a.x < b.x;
	if (a.y != b.y) return a.y < b.y;
	return a.z < b.z;
}
