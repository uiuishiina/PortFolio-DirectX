#pragma once

#include"System/ClockSystem.h"
#include"System/InputSystem.h"
#include"System/WindowsSystem.h"
#include"System/DebugSystem.h"
#include"System/RendererSystem.h"
#include"System/ColliderSystem.h"
#include"System/PhysicsSystem.h"
#include"System/SceneManager.h"
#include"System/TransformSystem.h"
#include"System/UISystem.h"
#include"System/ThreadSystem.h"

namespace App
{

	template<>
	struct SystemTraits<InputSystem> :
		SystemDependency<
		TypeList<EntityManager>,
		TypeList<>,
		TypeList<EntityManager>
		>
	{};

	template<>
	struct SystemTraits<ThreadSystem> :
		SystemDependency<
		TypeList<>,
		TypeList<>,
		TypeList<>
		>
	{};

	template<>
	struct SystemTraits<TransformSystem> :
		SystemDependency<
		TypeList<>,
		TypeList<>,
		TypeList<EntityManager>
		>
	{};

	template<>
	struct SystemTraits<SceneManager> :
		SystemDependency<
		TypeList<EntityManager,WindowsSystem>,
		TypeList<>,
		TypeList<EntityManager>
		>
	{};

	template<>
	struct SystemTraits<RendererSystem> :
		SystemDependency<
		TypeList<EntityManager,WindowsSystem,DebugSystem, SceneManager>,
		TypeList<PhysicsSystem>,
		TypeList<EntityManager>
		>
	{};

	template<>
	struct SystemTraits<PhysicsSystem> :
		SystemDependency<
		TypeList<>,
		TypeList<EntityManager, ColliderSystem>,
		TypeList<EntityManager,RendererSystem>
		>
	{};

	template<>
	struct SystemTraits<ColliderSystem> :
		SystemDependency<
		TypeList<>,
		TypeList<EntityManager>,
		TypeList<EntityManager,RendererSystem>
		>
	{};

	template<>
	struct SystemTraits<WindowsSystem> :
		SystemDependency<
		TypeList<>,
		TypeList<>,
		TypeList<>
		>
	{};

	template<>
	struct SystemTraits<UISystem> :
		SystemDependency<
		TypeList<WindowsSystem>,
		TypeList<>,
		TypeList<EntityManager,WindowsSystem>
		>
	{};

	template<>
	struct SystemTraits<ClockSystem> :
		SystemDependency<
		TypeList<>,
		TypeList<>,
		TypeList<>
		>
	{};

	template<>
	struct SystemTraits<DebugSystem> :
		SystemDependency<
		TypeList<>,
		TypeList<>,
		TypeList<>
		>
	{};

	template<>
	struct SystemTraits<EntityManager> :
		SystemDependency<
		TypeList<DebugSystem>,
		TypeList<SceneManager>,
		TypeList<DebugSystem>
		>
	{};

}