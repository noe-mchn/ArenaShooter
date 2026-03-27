#include "FBXReader.h"
#include <fstream>
#include <OgreSceneManager.h>
#include <OgreManualObject2.h>
#include <OgreItem.h>

std::vector<uint8_t> FBXReader::loadFile(const char* path)
{
	std::ifstream file(path, std::ios::binary);

	if (!file)
		return std::vector<uint8_t>();

	file.seekg(0, std::ios::end);
	std::streamsize size = file.tellg();
	file.seekg(0, std::ios::beg);

	std::vector<uint8_t> buffer(size);
	file.read(reinterpret_cast<char*>(buffer.data()), size);

	return buffer;
}

void FBXReader::extractTransform(const ofbx::DMatrix& matrix, Ogre::Vector3& position, Ogre::Quaternion& rotation,
	Ogre::Vector3& scale)
{
	// Extract position from last column
	position.x = static_cast<float>(matrix.m[12]);
	position.y = static_cast<float>(matrix.m[13]);
	position.z = static_cast<float>(matrix.m[14]);

	// Extract basis vectors from first 3 columns
	Ogre::Vector3 right(matrix.m[0], matrix.m[1], matrix.m[2]);
	Ogre::Vector3 up(matrix.m[4], matrix.m[5], matrix.m[6]);
	Ogre::Vector3 forward(matrix.m[8], matrix.m[9], matrix.m[10]);

	// Scale is the length of each basis vector
	scale.x = right.length();
	scale.y = up.length();
	scale.z = forward.length();

	// Normalize basis vectors to get pure rotation
	if (scale.x > 0.0001f)
		right /= scale.x;
	if (scale.y > 0.0001f)
		up /= scale.y;
	if (scale.z > 0.0001f)
		forward /= scale.z;

	// Build rotation matrix from normalized basis vectors
	Ogre::Matrix3 rotationMatrix;
	rotationMatrix[0][0] = right.x; rotationMatrix[0][1] = up.x; rotationMatrix[0][2] = forward.x;
	rotationMatrix[1][0] = right.y; rotationMatrix[1][1] = up.y; rotationMatrix[1][2] = forward.y;
	rotationMatrix[2][0] = right.z; rotationMatrix[2][1] = up.z; rotationMatrix[2][2] = forward.z;

	// Convert rotation matrix to quaternion
	rotation.FromRotationMatrix(rotationMatrix);
}

Ogre::Item* FBXReader::createItemFromFBX(Ogre::SceneManager* sceneMgr, const ofbx::Mesh* mesh, int meshIdx)
{
	const ofbx::Geometry* geometry = mesh->getGeometry();
	if (!geometry)
		return nullptr;

	const ofbx::GeometryData& data = geometry->getGeometryData();

	// Get vertex attributes from FBX
	ofbx::Vec3Attributes positions = data.getPositions();
	ofbx::Vec3Attributes normals = data.getNormals();
	ofbx::Vec2Attributes uvs = data.getUVs();

	if (positions.count == 0)
		return nullptr;

	// Build mesh manually from FBX data
	Ogre::ManualObject* manualGO = sceneMgr->createManualObject();
	manualGO->begin("Default", Ogre::OT_TRIANGLE_LIST);
	int partitionCount = data.getPartitionCount();

	if (partitionCount > 0)
	{
		// Process partitioned geometry (complex meshes)
		int vertexCount = 0;

		for (int partition = 0; partition < partitionCount; partition++)
		{
			ofbx::GeometryPartition geometryP = data.getPartition(partition);
			for (int i = 0; i < geometryP.polygon_count; i++)
			{
				const auto& polygon = geometryP.polygons[i];
				int polygonStart = vertexCount;

				// Add vertices for this polygon
				for (int j = 0; j < polygon.vertex_count; j++)
				{
					int idx = polygon.from_vertex + j;
					ofbx::Vec3 position = positions.get(idx);
					manualGO->position(position.x, position.y, position.z);

					if (normals.count > idx)
					{
						ofbx::Vec3 normal = normals.get(idx);
						manualGO->normal(normal.x, normal.y, normal.z);
					}
					if (uvs.count > idx)
					{
						ofbx::Vec2 uv = uvs.get(idx);
						manualGO->textureCoord(uv.x, 1.0f - uv.y); // Flip V coordinate
					}
					vertexCount++;
				}

				// Triangulate polygon using fan method
				for (int j = 1; j < polygon.vertex_count - 1; j++)
				{
					manualGO->triangle(polygonStart, polygonStart + j, polygonStart + j + 1);
				}
			}
		}
	}
	else
	{
		// Process simple geometry (no partitions)
		for (int i = 0; i < positions.count; i++)
		{
			ofbx::Vec3 position = positions.get(i);
			manualGO->position(position.x, position.y, position.z);

			if (normals.count > i)
			{
				ofbx::Vec3 normal = normals.get(i);
				manualGO->normal(normal.x, normal.y, normal.z);
			}
			if (uvs.count > i)
			{
				ofbx::Vec2 uv = uvs.get(i);
				manualGO->textureCoord(uv.x, 1.0f - uv.y);
			}
		}

		// Create triangles from vertex list
		for (int i = 0; i < positions.count; i += 3)
		{
			if (i + 2 < positions.count)
				manualGO->triangle(i, i + 1, i + 2);
		}
	}

	manualGO->end();

	// Convert manual object to mesh
	Ogre::String meshName = "FBXMesh_" + Ogre::StringConverter::toString(meshIdx) +
		"_" + Ogre::StringConverter::toString(rand());
	manualGO->convertToMesh(meshName);

	// Create renderable item from mesh
	Ogre::Item* item = sceneMgr->createItem(meshName, Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME,
		Ogre::SCENE_DYNAMIC);

	sceneMgr->destroyManualObject(manualGO);

	return item;
}