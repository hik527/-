#include "../../../stdafx.h"
#include "Entity.h"

// メソッドの実体はここに記述する.
namespace Scripts::Entity
{
	Entity::Context::Context(const Vec2& _pos, const ColorF& _color)
		: pos(_pos)
		, color(_color)
	{}
}
