#pragma once

struct IRenderPaintSVG
{
	enum EType
	{
		STATIC = 1,
		RIGID = 2,
		WHEELEDVEHICLE = 3,
		ROPE_EX = 4,
		PARTICLE = 5,
		ARTICULATED = 6,
		ROPE = 7,
		SOFT = 8,
		SPACESHIP = 10,
		ACTOR = 11,
		PLANET = 12,
		SOFT_EX = 13,
		HOVER = 14
	};

	virtual ~IRenderPaintSVG() = default;
	virtual void PrepareUpdate() = 0;
	virtual void Activate() = 0;
	virtual void Deactivate() = 0;
	virtual void Update() = 0;
	virtual EType GetType() const = 0;
};
