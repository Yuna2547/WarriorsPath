#include "bulletcomponent.h"

BulletComponent::BulletComponent(c3d::GameObject* owner)
	: Component(owner)
{
}

BulletComponent::BulletComponent(ga::core::CttiDeserializer& deserializer)
	: Component(deserializer)
{
}
