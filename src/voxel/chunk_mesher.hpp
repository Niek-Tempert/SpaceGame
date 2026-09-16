#pragma once

#include <glad/glad.h>
#include <glm/vec3.hpp>

#include <rendering/renderable.hpp>

class Voxel;

class ChunkMesher : public Renderable {
public:
	typedef glm::ivec3 ChunkID;
	typedef glm::ivec3 CellID;

	ChunkMesher(const Voxel* parent);
	~ChunkMesher();

	void update(const Voxel *voxel, const ChunkID &chunk_id);
	void render() const override;

protected:
	glm::mat4x4 getTransform() const override;
	std::vector<glm::vec3> getVertices() const override;
	std::vector<glm::vec3> getColors() const override;
	std::vector<glm::vec3> getNormals() const override;
	std::vector<glm::vec2> getUVs() const override;
	std::vector<u32> getIndices() const override;
	GLuint getShader() const override;

private:
	std::vector<glm::vec3> m_vertices;
	std::vector<glm::vec3> m_colors;
	std::vector<glm::vec3> m_normals;
	std::vector<glm::vec2> m_uvs;
	std::vector<u32> m_indices;

	glm::mat4 m_transform;
	const Voxel* m_voxel;
	
	GLuint m_texture;
};
