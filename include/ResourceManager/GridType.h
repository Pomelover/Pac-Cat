#pragma once

namespace Grid
{
	constexpr int GridTypeNum = 7;
	enum GridType
	{
		Empty,
		HorizontalWall,
		VerticalWall,
		LUCorner,
		LDCorner,
		RUCorner,
		RDCorner,
		Invalid,
	};

	inline GridType getGridType(int type)
	{
		switch (type)
		{
		case 0: return GridType::Empty;
		case 1: return GridType::HorizontalWall;
		case 2: return GridType::VerticalWall;
		case 3: return GridType::LUCorner;
		case 4: return GridType::LDCorner;
		case 5: return GridType::RUCorner;
		case 6: return GridType::RDCorner;
		default:
			return GridType::Invalid;
		}
	}
}