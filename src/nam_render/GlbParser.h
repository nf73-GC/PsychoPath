#pragma once

namespace nam
{
	struct Mesh;

	struct GLBHeader
	{
		u32 magic;
		u32 version;
		u32 length;
	};

	struct ChunkHeader
	{
		u32 length;
		u32 type;
	};

	class GlbParser
	{
	public:
		static bool LoadGlb(Mesh* p_target, std::wstring path);
	};
}

