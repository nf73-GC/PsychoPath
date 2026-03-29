#include "pch.h"
#include "GlbParser.h"

#include <json.hpp>

#include "Mesh.h"

namespace nam
{
	bool GlbParser::LoadGlb(Mesh* p_target, std::wstring path)
	{
		std::ifstream file(path, std::ios::binary);

		if (!file.is_open())
			return false;

		GLBHeader header = {};
		file.read((char*)&header, sizeof(header));

		if (header.magic != 0x46546C67 || header.version != 2)
		{
			_ASSERT(false && "Not a Glb !");
			return false;
		}

		ChunkHeader jsonChunk = {};
		file.read((char*)&jsonChunk, 8);

		if (jsonChunk.type != 0x4E4F534A)
			return false;

		std::vector<char> json(jsonChunk.length);
		file.read(json.data(), jsonChunk.length);

		ChunkHeader binChunk = {};
		file.read((char*)&binChunk, 8);
		std::vector<u8> bin(binChunk.length);
		file.read((char*)bin.data(), binChunk.length);

		std::string jsonStr(json.begin(), json.end());
		nlohmann::json doc;

		try {
			doc = nlohmann::json::parse(jsonStr);
		}
		catch (const std::exception& e) {
			Print("Error JSON: ", e.what());
			return false;
		}

		auto& mesh = doc["meshes"][0];
		auto& primitive = mesh["primitives"][0];

		//indices
		int idxAccessorIndex = primitive["indices"].get<int>();
		auto& idxAccessor = doc["accessors"][idxAccessorIndex];
		int idxBVIndex = idxAccessor["bufferView"].get<int>();
		auto& idxBV = doc["bufferViews"][idxBVIndex];
		size idxOffset = idxBV.value("byteOffset", 0) + idxAccessor.value("byteOffset", 0);
		size idxCount = idxAccessor["count"];

		int compType = idxAccessor["componentType"];
		if (compType == 5123) // uint16
		{
			const u8* data = bin.data() + idxOffset;

			for (size_t i = 0; i < idxCount; i++)
			{
				u16 v;
				memcpy(&v, data + i * 2, 2);
				p_target->m_indices.push_back((u32)v);
			}
		}
		else if (compType == 5125) // uint32
		{
			const u8* data = bin.data() + idxOffset;

			for (size_t i = 0; i < idxCount; i++)
			{
				u32 v;
				memcpy(&v, data + i * 2, 2);
				p_target->m_indices.push_back(v);
			}
		}

		auto& posAccessor = doc["accessors"][0];
		size posOffset = doc["bufferViews"][posAccessor["bufferView"].get<int>()]["byteOffset"]
			+ posAccessor.value("byteOffset", 0);

		auto& normalAccessor = doc["accessors"][1];
		size normOffset = doc["bufferViews"][normalAccessor["bufferView"].get<int>()]["byteOffset"]
			+ normalAccessor.value("byteOffset", 0);

		auto& uvAccessor = doc["accessors"][2];
		size uvOffset = doc["bufferViews"][uvAccessor["bufferView"].get<int>()]["byteOffset"]
			+ uvAccessor.value("byteOffset", 0);

		const float* pos = (float*)(bin.data() + posOffset);
		const float* normal = (float*)(bin.data() + normOffset);
		const float* uv = (float*)(bin.data() + uvOffset);

		for (size i = 0; i < posAccessor["count"]; i++)
		{
			XMFLOAT3 p
			(
				pos[i * 3 + 0],
				pos[i * 3 + 1],
				pos[i * 3 + 2]
			);

			XMFLOAT3 n
			(
				normal[i * 3 + 0],
				normal[i * 3 + 1],
				normal[i * 3 + 2]
			);

			XMFLOAT2 t
			(
				uv[i * 2 + 0],
				uv[i * 2 + 1]
			);

			p_target->m_vertices.push_back({ p, {1, 1, 1, 1}, t, n });
		}

	
		auto& jointsAccessor = doc["accessors"][3];
		auto& weightsAccessor = doc["accessors"][4];
	}
}