#include"RendererSystem.h"

#include"../../DirectX/CoreContext.h"
#include"../../DirectX/ContainerContext.h"
#include"../../DirectX/ClassModule/DescriptorGroup/ConstantBufferGroup.h"

using namespace DirectX;

namespace
{
	constexpr int transform_register_index = 1;
	constexpr int camera_register_index = 0;
}

namespace App
{

	class InitializeRendererCore
	{
	public:

		static bool init_core(
			App::DebugSystem* debug,
			App::WindowsSystem* window,
			CoreContext* core,
			ContainerContext* container,
			uint32_t buffer_size,
			uint32_t resource_size,
			std::initializer_list<DirectX::ClassModule::desc::DescriptorHeapAllocatorDesc> heap_descs
		)
		{

			HRESULT hr{};
			{
				//	DXGI作成
				hr = core->dxgi_.initialize_DXGI();
				if (FAILED(hr)) {
					debug->debug_error_log(
						"initialize_DXGI FAILED",
						debug->to_HRESULT(hr)
					);
					return false;
				}

				//	Device作成
				hr = core->device_.create_device(core->dxgi_.get_adapter());
				if (FAILED(hr)) {
					debug->debug_error_log(
						"create_device FAILED",
						debug->to_HRESULT(hr)
					);
					return false;
				}
			}

			auto* device = core->device_.get();

			//	描画用コマンドキュー作成
			hr = core->graphic_queue.create_queue(
				device,
				D3D12_COMMAND_LIST_TYPE_DIRECT
			);
			if (FAILED(hr)) {
				debug->debug_error_log(
					"create_queue FAILED",
					debug->to_HRESULT(hr)
				);
				return false;
			}

			//	フェンス作成
			hr = core->fence_.create_fence(
				device
			);
			if (FAILED(hr)) {
				debug->debug_error_log(
					"create_fence FAILED",
					debug->to_HRESULT(hr)
				);
				return false;
			}

			//	フレームリソース作成
			core->frame_resources.resize(resource_size);

			//	フレームリソース作成
			for (auto& resource : core->frame_resources) {

				resource = std::make_unique<ClassModule::FrameResource>();
				const auto hr = resource->initialize_resources(
					device,
					&core->fence_
				);
				if (FAILED(hr)) {
					debug->debug_error_log(
						"initialize_resources FAILED",
						debug->to_HRESULT(hr)
					);
					return false;
				}
			}

			//	描画用コマンドリスト作成
			hr = core->graphic_list.create_list(
				device,
				core->frame_resources[0]->get_allocator().get(),
				D3D12_COMMAND_LIST_TYPE_DIRECT
			);
			if (FAILED(hr)) {
				debug->debug_error_log(
					"create_list FAILED",
					debug->to_HRESULT(hr)
				);
				return false;
			}

			auto [w, h] = window->get_window_size();

			//	スワップチェーン作成
			hr = core->swapchain_.create_swapchain(
				core->dxgi_.get_factory(),
				core->graphic_queue.get(),
				window->get_hwnd(),
				w,
				h,
				buffer_size
			);
			if (FAILED(hr)) {
				debug->debug_error_log(
					"create_swapchain FAILED",
					debug->to_HRESULT(hr)
				);
				return false;
			}

			//	現在インデックス管理クラス作成
			if (!core->back_buffer_index->initialize_index(core->swapchain_.get())) {
				debug->debug_error_log(
					"back_buffer_index FAILED",
					debug->to_HRESULT(hr)
				);
				return false;
			}

			if (!core->frame_resource_index->initialize_index(core->frame_resources.size())) {
				debug->debug_error_log(
					"frame_resource_index FAILED",
					debug->to_HRESULT(hr)
				);
				return false;
			}

			//	ディスクリプタヒープ作成
			for (auto& heap_desc : heap_descs) {

				auto heap_manager = std::make_unique<ClassModule::DescriptorHeapAllocator>();

				hr = heap_manager->create_heap(
					device,
					heap_desc,
					static_cast<UINT>(core->back_buffer_index->get_size()),
					static_cast<UINT>(core->frame_resource_index->get_size())
				);
				if (FAILED(hr)) {
					debug->debug_error_log(
						"create_heap FAILED",
						debug->to_HRESULT(hr)
					);
					return false;
				}

				//	コンテナに追加
				if (!container->heap_container.add_heap_allocator(
					Container::DescriptorHeapKey{ heap_desc.type_ },
					std::move(heap_manager)
				)) {
					debug->debug_error_log(
						"add_heap_allocator FAILED",
						debug->to_HRESULT(hr)
					);
					return false;
				}
			}

			{
				//	バックバッファ作成
				auto rtv_heap__allocator = container->heap_container.get_heap_allocator(
					Container::DescriptorHeapKey{ D3D12_DESCRIPTOR_HEAP_TYPE_RTV }
				);

				hr = core->back_buffer_group.create_back_buffer_group(
					device,
					core->swapchain_.get(),
					rtv_heap__allocator,
					core->back_buffer_index.get()
				);
				if (FAILED(hr)) {
					debug->debug_error_log(
						"create_back_buffer_group FAILED",
						debug->to_HRESULT(hr)
					);
					return false;
				}
			}
			{

				//	デプスバッファ作成
				auto dsv_heap_allocator = container->heap_container.get_heap_allocator(
					Container::DescriptorHeapKey{ D3D12_DESCRIPTOR_HEAP_TYPE_DSV }
				);

				ClassObject::desc::DepthBufferDesc depth_desc{};

				depth_desc.width = w;
				depth_desc.height = h;

				hr = core->depth_buffer_group.create_depth_buffer_group(
					device,
					dsv_heap_allocator,
					core->back_buffer_index.get(),
					depth_desc
				);
				if (FAILED(hr)) {
					debug->debug_error_log(
						"create_depth_buffer_group FAILED",
						debug->to_HRESULT(hr)
					);
					return false;
				}
			}

			return true;
		}

	};

	RendererSystem::RendererSystem()
	{
		ISystem::name_ = "RendererSystem";
	}
	RendererSystem::~RendererSystem() = default;

	bool RendererSystem::init_system(SystemManager& manager)
	{
		auto* entity = manager.get_system<EntityManager>();
		auto* window = manager.get_system<WindowsSystem>();
		auto* debug = manager.get_system<DebugSystem>();
		auto* thread = manager.get_system<ThreadSystem>();

		if (!entity || !window || !debug || !thread)
		{
			return false;
		}
		if (
			!entity->is_initialize() ||
			!window->is_initialize() ||
			!debug->is_initialize()
			)
		{
			return false;
		}

		entity_ = entity;
		main_window = window;
		debug_ = debug;
		thread_ = thread;

		container_context = std::make_unique<ContainerContext>();
		core_context = std::make_unique<CoreContext>();

		if (!InitializeRendererCore::init_core(
			debug_,
			window,
			core_context.get(),
			container_context.get(),
			2,
			3,
			{
				{ 0, 1, 0, D3D12_DESCRIPTOR_HEAP_TYPE_RTV, D3D12_DESCRIPTOR_HEAP_FLAG_NONE },
				{ 0, 1, 0, D3D12_DESCRIPTOR_HEAP_TYPE_DSV, D3D12_DESCRIPTOR_HEAP_FLAG_NONE },
				{ 10, 0, 20, D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV, D3D12_DESCRIPTOR_HEAP_FLAG_SHADER_VISIBLE }
			}
		))
		{
			container_context = nullptr;
			core_context = nullptr;
			return false;
		}

		auto current_resource_index = core_context->frame_resource_index->get_current_index();


		//	フレームリソースリセット
		core_context->frame_resources[current_resource_index]->reset_frame_resource();

		//	コマンドアロケーター取得
		auto& allocator = core_context->frame_resources[current_resource_index]
			->get_allocator();

		//	コマンドリストリセット
		core_context->graphic_list.reset_list(allocator.get());

		for (auto& pipeline : pipelines_)
		{
			auto func_vec = pipeline->get_resource_order();
			for (auto& func : func_vec)
			{
				create_resource_func.push_back(func);
			}
		}

		if (!create_resource_func.empty())
		{
			for (auto& func : create_resource_func)
			{
				func(
					core_context.get(),
					container_context.get(),
					debug_
				);
			}
			create_resource_func.clear();

			for (auto& back : callback_func)
			{
				back();
			}
			callback_func.clear();
		}


		//	ここでpipeline初期化
		pipelines_.erase(
			std::remove_if(
				pipelines_.begin(),
				pipelines_.end(),
				[&](auto& pipeline)
				{
					return !pipeline->init_pipeline(
						core_context.get(),
						container_context.get(),
						debug_
					);
				}
			),
			pipelines_.end()
		);


		

		//	コマンドリストをクローズ
		core_context->graphic_list->Close();

		//	コマンドキューにコマンドリストを送信
		ID3D12CommandList* ppCommandLists[] = { core_context->graphic_list.get() };
		core_context->graphic_queue->ExecuteCommandLists(_countof(ppCommandLists), ppCommandLists);


		is_init = true;
		return true;
	}

	void RendererSystem::update_system()
	{

		//	このUpdateで利用するインデックスに変更する
		core_context->back_buffer_index->update_index();
		core_context->frame_resource_index->update_index();
		
		auto component_task = thread_->submit([&]() {
			for (auto& component : target_components.get_components())
			{
				component->update();
			}
			});

		auto camera_task = thread_->submit([&]() {
			for (auto& camera : camera_components.get_components())
			{
				camera->get_camera()->update_camera_object();
			}
			});
		
		auto lights_task = thread_->submit([&]() {
			for (auto& light : light_components.get_components())
			{
				light->update_buffer();
			}
			});

		auto current_resource_index = core_context->frame_resource_index->get_current_index();

		//	利用するインデックスから参照
		const auto wait = core_context->frame_resources[current_resource_index]
			->get_frame_value();

		//	使えるまで待機
		core_context->fence_.wait_to_completed_value(wait);

		if (component_task.has_value())
		{
			component_task.value().wait();
		}
		if (camera_task.has_value())
		{
			camera_task.value().wait();
		}
		if (lights_task.has_value())
		{
			lights_task.value().wait();
		}

		//	フレームリソースリセット
		core_context->frame_resources[current_resource_index]->reset_frame_resource();

		//	コマンドアロケーター取得
		auto& allocator = core_context->frame_resources[current_resource_index]
			->get_allocator();

		//	コマンドリストリセット
		core_context->graphic_list.reset_list(allocator.get());

		{
			auto* list = core_context->graphic_list.get();
			auto* back_buffer = core_context->back_buffer_group.get_current_instance();
			auto* depth_buffer = core_context->depth_buffer_group.get_current_instance();

			back_buffer->barrier_transition(
				list,
				D3D12_RESOURCE_STATE_RENDER_TARGET
			);

			auto create_task = thread_->submit([&]() {
				if (!create_resource_func.empty())
				{
					for (auto& func : create_resource_func)
					{
						func(
							core_context.get(),
							container_context.get(),
							debug_
						);
					}
					create_resource_func.clear();

					for (auto& back : callback_func)
					{
						back();
					}
					callback_func.clear();
				}
				});

			float color[4] = { 0,0,0,1 };
			list->ClearRenderTargetView(
				back_buffer->get_RTV_handle(),
				color,
				0,
				nullptr
			);
			list->ClearDepthStencilView(
				depth_buffer->get_DSV_handle(),
				D3D12_CLEAR_FLAG_DEPTH,
				1.0f,
				0,
				0,
				nullptr
			);

			D3D12_CPU_DESCRIPTOR_HANDLE rtv_handle[] = { back_buffer->get_RTV_handle() };

			D3D12_CPU_DESCRIPTOR_HANDLE dsv_handle = depth_buffer->get_DSV_handle();

			list->OMSetRenderTargets(
				1,
				rtv_handle,
				false,
				&dsv_handle
			);

			ID3D12DescriptorHeap* p[] = {
				container_context->heap_container.get_heap_allocator(
					Container::DescriptorHeapKey{ D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV }
				)->get_heap()->get()
			};

			list->SetDescriptorHeaps(1, p);

			if (create_task.has_value())
			{
				create_task.value().wait();
			}

			if (main_camera)
			{
				if (!target_chasu.empty())
				{
					for (auto& pipeline : pipelines_) {
						pipeline->execute_pipeline(
							main_camera,
							target_chasu
						);
					}
				}
			}
			else
			{
				debug_->debug_error_log(
					"Main Camera Not Set"
				);
			}

			back_buffer->barrier_transition(
				list,
				D3D12_RESOURCE_STATE_PRESENT
			);
		}

		//	コマンドリストをクローズ
		core_context->graphic_list->Close();

		//	コマンドキューにコマンドリストを送信
		ID3D12CommandList* ppCommandLists[] = { core_context->graphic_list.get() };
		core_context->graphic_queue->ExecuteCommandLists(_countof(ppCommandLists), ppCommandLists);

		//	シグナルを送って配列に保存
		core_context->frame_resources[current_resource_index]
			->end_frame_signal(core_context->graphic_queue.get());

		auto hr = core_context->swapchain_.present();
		if (FAILED(hr))
		{
			debug_->debug_error_log(
				"create_depth_buffer_group FAILED",
				debug_->to_HRESULT(hr)
			);
		}

	}

	void RendererSystem::shutdown_system()
	{
		if (is_init)
		{
			//	GPUに投入済みのすべてのコマンドが完了するまで待機
			//	アプリケーション終了時は次フレームが存在しないため通常のフレーム同期ではなく終了用のFenceを使用する

			const auto signal = core_context->fence_.signal(core_context->graphic_queue.get());
			core_context->fence_.wait_to_completed_value(signal);


			entity_->remove_component_to_all<RendererComponent>();
			entity_->remove_component_to_all<TransformComponent>();
			entity_->remove_component_to_all<MeshComponent>();

		}
	}

	SharedPtr<MeshComponent> RendererSystem::create_mesh_component(const std::string& mesh_name)
	{
		auto component = mesh_components.create_component(
			container_context->draw_object_container.get_draw_object(
				Container::DrawObjectKey{ mesh_name.c_str() }
			)
		);
		return component;
	}

	SharedPtr<CameraComponent> RendererSystem::create_camera_component(const std::string& camera_name)
	{
		auto component = camera_components.create_component(
			container_context->camera_object_container.get_camera_object(
				Container::CameraObjectKey{ camera_name.c_str() }
			)
		);
		return component;
	}

	SharedPtr<LightComponent> RendererSystem::create_light_component()
	{
		auto component = light_components.create_component();
		if (!component->create_buffer(
			core_context.get(),
			container_context.get()
		))
		{
			return nullptr;
		}

		return component;
	}

	LightComponent::LightComponent(
		const ComponentUniqueID& id,
		RemoveFunc func
	)
		:
		IComponent{ id,func }
	{
		buffer_ = std::make_unique<light_buffer>();
	}

	bool LightComponent::create_buffer(
		DirectX::CoreContext* core,
		DirectX::ContainerContext* container
	) {

		const auto hr = buffer_->create_constant_buffer_group(
			core->device_.get(),
			container->heap_container.get_heap_allocator(
				Container::DescriptorHeapKey{ D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV }
			),
			core->frame_resource_index.get(),
			data_
		);

		return FAILED(hr) ? false : true;
	}

	void LightComponent::update_buffer()
	{
		buffer_->update_buffer(data_);
	}

	std::unique_ptr<RendererComponent::RendererBuffer> RendererSystem::create_data()
	{
		auto data = std::make_unique<RendererComponent::RendererBuffer>();

		const auto hr = data->create_constant_buffer_group(
			core_context->device_.get(),
			container_context->heap_container.get_heap_allocator(
				Container::DescriptorHeapKey{ D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV }
			),
			core_context->frame_resource_index.get(),
			RendererData{}
		);
		if (FAILED(hr))
		{
			return nullptr;
		}

		return data;
	}

	TransformItem::TransformItem(
		TransformComponent* component
	) :
		component_{ component }
	{
		buffer_ = std::make_unique<TransformItem::transform_buffer>();
	}

	TransformItem::~TransformItem() = default;

	bool TransformItem::create_item(
		DirectX::CoreContext* core,
		DirectX::ContainerContext* container
	)
	{
		const auto& transform = component_->get_transform();

		const auto hr = buffer_->create_constant_buffer_group(
			core->device_.get(),
			container->heap_container.get_heap_allocator(
				Container::DescriptorHeapKey{ D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV }
			),
			core->frame_resource_index.get(),
			transform.get_matrix()
		);

		previous_transform = transform;
		index_size = core->frame_resource_index->get_size();

		return FAILED(hr) ? false : true;
	}

	void TransformItem::update_buffer()
	{
		const auto transform = component_->get_transform();
		if (transform != previous_transform)
		{
			previous_transform = transform;
			dirty_size = index_size;
		}

		if (dirty_size <= 0)
		{
			return;
		}

		buffer_->update_buffer(
			transform.get_matrix()
		);

		--dirty_size;
	}

	RectTransformItem::RectTransformItem(
		RectTransformComponent* component
	):
		component_{component}
	{
		buffer_ = std::make_unique<RectTransformItem::rect_buffer>();
	}

	RectTransformItem::~RectTransformItem() = default;


	bool RectTransformItem::create_item(
		DirectX::CoreContext* core,
		DirectX::ContainerContext* container
	)
	{
		const auto rect = component_->get_transform();

		const auto hr = buffer_->create_constant_buffer_group(
			core->device_.get(),
			container->heap_container.get_heap_allocator(
				Container::DescriptorHeapKey{ D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV }
			),
			core->frame_resource_index.get(),
			rect
		);

		previous_transform = rect;
		index_size = core->frame_resource_index->get_size();

		return FAILED(hr) ? false : true;
	}

	void RectTransformItem::update_buffer()
	{
		const auto rect = component_->get_transform();
		if (rect != previous_transform)
		{
			previous_transform = rect;
			dirty_size = index_size;
		}

		if (dirty_size <= 0)
		{
			return;
		}

		buffer_->update_buffer(
			rect
		);

		--dirty_size;
	}

	void RendererComponent::update()
	{
		item_->update_buffer();
		buffer_->update_buffer(renderer_data);
	}

}