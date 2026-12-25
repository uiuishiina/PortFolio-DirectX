#pragma once
#include"IRendererPipeline.h"
#include"../../Component/RendererComponent/MeshComponent.h"

#include"../../../DirectX/CoreContext.h"
#include"../../../DirectX/ContainerContext.h"
#include"../../../DirectX/Resource/ShaderList.h"
#include"../../../DirectX/Resource/PiplineStateList.h"

#include"../CreateResourceFunc/CreateStaticConstantBufferFunc.h"
#include"../CreateResourceFunc/CreateTextureFunc.h"

#include"../DebugSystem.h"

namespace App
{
	/*
		描画パイプライン

		初期化と実行の関数を用意
	*/

	class MeshRedererPipelineBase : public IRendererPipeline
	{
		using RootSignature = DirectX::ClassObject::RootSignature;
		using PipelineState = DirectX::ClassObject::PipelineState;
		using CommandList = DirectX::ClassObject::CommandList;

		using UsingShader = DirectX::Resource::Shaders::UsingShader;
		using UsingRootSignature = DirectX::Resource::RootSignatures::UsingRootSignature;
		using UsingPiplineState = DirectX::Resource::PiplineStates::UsingPiplineState;

	public:

		using IRendererPipeline::init_pipeline;
		using IRendererPipeline::execute_pipeline;

	protected:

		RootSignature* root_{};
		PipelineState* pipeline_{};

		CommandList* list_{};

		struct pipelineRef
		{
			DirectX::CoreContext* core{};
			DirectX::ContainerContext* container{};
			DebugSystem* debug{};
		};


		bool create_shader(
			const pipelineRef& ref,
			const UsingShader& desc
		)
		{
			if (ref.container->shader_container.get_shader(
				DirectX::Container::ShaderKey{ desc.first.c_str() }
			))
			{
				return true;
			}

			auto shader = std::make_unique<DirectX::ClassObject::ShaderCompiler>();
			const auto hr = shader->compile_shader(desc.second);
			if (FAILED(hr))
			{
				if (ref.debug)
				{
					ref.debug->debug_error_log("Shader Compile Failed : Name = ", desc.first);
					ref.debug->debug_error_log(ref.debug->to_HRESULT(hr));
				}
				return false;
			}
			if (!ref.container->shader_container.add_shader(
				DirectX::Container::ShaderKey{ desc.first.c_str() },
				std::move(shader)
			))
			{
				if (ref.debug)
				{
					ref.debug->debug_error_log("Add Create Failed : Name = ", desc.first);
				}
				return false;
			}

			return true;
		}

		bool create_root(
			const pipelineRef& ref,
			const UsingRootSignature& desc
		)
		{
			if(ref.container->root_signature_container.get_root_signature(
				DirectX::Container::RootSignatureKey{ desc.first.c_str() }
			))
			{
				return true;
			}

			auto ins = std::make_unique<RootSignature>();
			const auto hr = ins->create_root_signature(
				ref.core->device_,
				desc.second
			);
			if (FAILED(hr))
			{
				if (ref.debug)
				{
					ref.debug->debug_error_log("RootSignature Create Failed : Name = ", desc.first.c_str());
					ref.debug->debug_error_log(ref.debug->to_HRESULT(hr));
				}
				return false;
			}

			if (!ref.container->root_signature_container.add_root_signature(
				DirectX::Container::RootSignatureKey{ desc.first.c_str() },
				std::move(ins)
			))
			{
				if (ref.debug)
				{
					ref.debug->debug_error_log("Add RootSignature Failed : Name = ", desc.first.c_str());
				}
				return false;
			}

			return true;
		}

		bool create_pipline(
			const pipelineRef& pipeline_ref,
			const UsingPiplineState& pipline_desc
		)
		{
			const auto& [name, ref, desc] = pipline_desc;

			if (pipeline_ref.container->pipline_state_container.get_pipline_state(
				DirectX::Container::PiplineStateKey{ name.c_str() }
			))
			{
				return true;
			}

			const auto copy_desc = DirectX::ClassObject::desc::Factory::PipelineStateDescFactory::create_desc(
				&pipeline_ref.container->root_signature_container,
				&pipeline_ref.container->shader_container,
				desc,
				ref
			);

			auto pipeline = std::make_unique<PipelineState>();
			const auto hr = pipeline->create_pipline(
				pipeline_ref.core->device_,
				copy_desc
			);
			if (FAILED(hr))
			{
				if (pipeline_ref.debug)
				{
					pipeline_ref.debug->debug_error_log("PipelineState Create Failed : Name = ", name);
					pipeline_ref.debug->debug_error_log(pipeline_ref.debug->to_HRESULT(hr));
				}
				return false;
			}

			if (!pipeline_ref.container->pipline_state_container.add_pipline_state(
				DirectX::Container::PiplineStateKey{ name.c_str() },
				std::move(pipeline)
			))
			{
				if (pipeline_ref.debug)
				{
					pipeline_ref.debug->debug_error_log("Add PipelineState Failed : Name = ", name);
				}
				return false;
			}
			return true;
		}
	};

	class RectTransformMeshPipeline final : public MeshRedererPipelineBase
	{
	public:
		struct ScreenData
		{
			HandyItems::Math::Float2 screen_size = { 1280,720 };
		};

		explicit RectTransformMeshPipeline(
			const ScreenData& data
		)
		{
			//	中央を０とするため端のサイズは半分になる
			data_ = { data.screen_size / 2 };
		}

		std::vector<CreateResourceFunc> get_resource_order() override
		{
			auto func = CreateStaticConstnatBufferFunc::create_static_constant_buffer_func(
				"ScreenData",
				data_
			);

			return { func };
		}

		bool init_pipeline(
			DirectX::CoreContext* core,
			DirectX::ContainerContext* container,
			DebugSystem* debug
		) override
		{
			
			auto* data = container->static_resource_container.get_static_resource(
				DirectX::Container::StaticResourceKey("ScreenData")
			);
			if (!data)
			{
				return false;
			}

			screen_data = dynamic_cast<CreateStaticConstnatBufferFunc::StaitcConstantBuffer<ScreenData>*>(data);

			const auto& vertex = DirectX::Resource::Shaders::UIVertex;
			const auto& pixel = DirectX::Resource::Shaders::ConstantPixel;

			MeshRedererPipelineBase::pipelineRef ref{ core ,container ,debug };

			if (!create_shader(ref,vertex) || !create_shader(ref,pixel))
			{
				return false;
			}

			//	既存定義を活用
			const auto& root_desc = DirectX::Resource::RootSignatures::UI;

			if (!create_root(ref, root_desc))
			{
				return false;
			}

			root_ = container->root_signature_container.get_root_signature(
				DirectX::Container::RootSignatureKey{ root_desc.first.c_str() }
			);

			//	既存定義を活用
			const auto& pipline_desc = DirectX::Resource::PiplineStates::UI;

			if (!create_pipline(ref, pipline_desc))
			{
				return false;
			}

			const auto& [name, refName, desc] = pipline_desc;

			pipeline_ = container->pipline_state_container.get_pipline_state(
				DirectX::Container::PiplineStateKey{ name.c_str() }
			);
			
			list_ = &core->graphic_list;
			if (!list_) {
				if (debug)
				{
					debug->debug_error_log("Get CommandList Failed : class Name = RectTransformMeshPipeline");
				}
				return false;
			}
			
			if (debug)
			{
				debug->debug_log("Create Pipeline SUCCEEDED : Name = RectTransformMeshPipeline");
			}

			return true;
		}

		void execute_pipeline(
			MainCamera* camera,
			const std::span<Entity*> entitys
		) override
		{
			std::vector<
				std::tuple<
				RendererComponent*,
				MeshComponent*
				>
			> vec{};

			for (auto& entity : entitys)
			{
				auto* renderer = entity->get_component<RendererComponent>();
				auto* mesh = entity->get_component<MeshComponent>();
				auto* rect = entity->get_component<RectTransformComponent>();
				if (renderer && mesh && rect)
				{
					if (!renderer->get_active())
					{
						continue;
					}

					const auto flag = renderer->get_flag();
					if (
						flag == PipelineFlag::None ||
						flag == PipelineFlag::UI
						)
					{
						vec.push_back(
							std::make_tuple(
								renderer,
								mesh
							)
						);
					}	
				}	
			}

			if (vec.empty())
			{
				return;
			}

			auto* list = list_->get();

			list->SetGraphicsRootSignature(root_->get());

			list->SetPipelineState(pipeline_->get());

			camera->set_view_port(list);

			screen_data->set_constant_buffer(
				1,
				list
			);
			/*
				セットするレジスター番号は、統一ではなく
				詰めて指定する必要があることが分かった
			*/
			for (auto& [renderer, mesh] : vec)
			{

				auto data = renderer->get_buffer();
				data->get_current_instance()->set_constant_buffer(
					0,
					list
				);
				auto rect_item = static_cast<RectTransformItem*>(renderer->get_transform_item());
				rect_item->get_buffer()->get_current_instance()->set_constant_buffer(
					2,
					list
				);
				mesh->get_mesh()->draw(list);
			}
		}

	private:

		ScreenData data_{};
		CreateStaticConstnatBufferFunc::StaitcConstantBuffer<ScreenData>* screen_data{};

	};


	class TransformMeshPipeline final : public MeshRedererPipelineBase
	{
		
	public:

		bool init_pipeline(
			DirectX::CoreContext* core,
			DirectX::ContainerContext* container,
			DebugSystem* debug
		) override
		{

			const auto& vertex = DirectX::Resource::Shaders::ConstantVertex;
			const auto& pixel = DirectX::Resource::Shaders::ConstantPixel;

			MeshRedererPipelineBase::pipelineRef ref{ core ,container ,debug };

			if (!create_shader(ref, vertex) || !create_shader(ref, pixel))
			{
				return false;
			}

			//	既存定義を活用
			const auto& root_desc = DirectX::Resource::RootSignatures::Constant;

			if (!create_root(ref, root_desc))
			{
				return false;
			}

			root_ = container->root_signature_container.get_root_signature(
				DirectX::Container::RootSignatureKey{ root_desc.first.c_str() }
			);

			//	既存定義を活用
			const auto& pipline_desc = DirectX::Resource::PiplineStates::Constant;

			if (!create_pipline(ref, pipline_desc))
			{
				return false;
			}

			const auto& [name, refName, desc] = pipline_desc;

			pipeline_ = container->pipline_state_container.get_pipline_state(
				DirectX::Container::PiplineStateKey{ name.c_str() }
			);

			list_ = &core->graphic_list;
			if (!list_) {
				if (debug)
				{
					debug->debug_error_log("Get CommandList Failed : class Name = TransformMeshPipeline");
				}
				return false;
			}
			
			if (debug)
			{
				debug->debug_log("Create Pipeline SUCCEEDED : Name = TransformMeshPipeline");
			}

			return true;
		}

		void execute_pipeline(
			MainCamera* camera,
			const std::span<Entity*> entitys
		) override
		{
			std::vector<
				std::tuple<
				RendererComponent*,
				MeshComponent*
				>
			> vec{};

			for (auto& entity : entitys)
			{
				auto* renderer = entity->get_component<RendererComponent>();
				auto* mesh = entity->get_component<MeshComponent>();
				auto* transform = entity->get_component<TransformComponent>();
				if (renderer && mesh && transform)
				{
					if (!renderer->get_active())
					{
						continue;
					}

					const auto flag = renderer->get_flag();
					if (
						flag == PipelineFlag::None ||
						flag == PipelineFlag::UnLit
						)
					{
						vec.push_back(
							std::make_tuple(
								renderer,
								mesh
							)
						);
					}
				}
			}

			if (vec.empty())
			{
				return;
			}

			list_->get()->SetGraphicsRootSignature(root_->get());

			list_->get()->SetPipelineState(pipeline_->get());

			camera->set_view_port(list_->get());
			camera->set_buffer(
				0,
				list_->get()
			);
			
			auto* list = list_->get();

			for (auto& component : vec)
			{
				auto& [renderer, mesh] = component;

				auto transform_item = static_cast<TransformItem*>(renderer->get_transform_item());
				transform_item->get_buffer()->get_current_instance()->set_constant_buffer(
					1,
					list
				);

				auto data = renderer->get_buffer();
				data->get_current_instance()->set_constant_buffer(
					2,
					list
				);
				mesh->get_mesh()->draw(list);
			}
		}
	};


	class NormalLithingPipeline final : public MeshRedererPipelineBase
	{
		
	public:
		using Vector3 = HandyItems::Math::Float3;

		explicit NormalLithingPipeline(
			const Vector3& main_light = {}
		) :
			main_light{ main_light }
		{
		}

		std::vector<CreateResourceFunc> get_resource_order() override
		{
			auto func = CreateStaticConstnatBufferFunc::create_static_constant_buffer_func(
				"MainLight",
				main_light
			);

			return { func };
		}

		bool init_pipeline(
			DirectX::CoreContext* core,
			DirectX::ContainerContext* container,
			DebugSystem* debug
		) override
		{

			const auto& vertex = DirectX::Resource::Shaders::NormalVertex;
			const auto& pixel = DirectX::Resource::Shaders::NormalPixel;

			MeshRedererPipelineBase::pipelineRef ref{ core ,container ,debug };

			if (!create_shader(ref, vertex) || !create_shader(ref, pixel))
			{
				return false;
			}

			//	既存定義を活用
			const auto& root_desc = DirectX::Resource::RootSignatures::Normal;

			if (!create_root(ref, root_desc))
			{
				return false;
			}

			root_ = container->root_signature_container.get_root_signature(
				DirectX::Container::RootSignatureKey{ root_desc.first.c_str() }
			);

			//	既存定義を活用
			const auto& pipline_desc = DirectX::Resource::PiplineStates::Normal;

			if (!create_pipline(ref, pipline_desc))
			{
				return false;
			}

			const auto& [name, refName, desc] = pipline_desc;

			pipeline_ = container->pipline_state_container.get_pipline_state(
				DirectX::Container::PiplineStateKey{ name.c_str() }
			);

			list_ = &core->graphic_list;
			if (!list_) {
				if (debug)
				{
					debug->debug_error_log("Get CommandList Failed : class Name = NormalLithingPipeline");
				}
				return false;
			}
			
			if (debug)
			{
				debug->debug_log("Create Pipeline SUCCEEDED : Name = NormalLithingPipeline");
			}

			return true;
		}

		void execute_pipeline(
			MainCamera* camera,
			const std::span<Entity*> entitys
		) override
		{
			std::vector<
				std::tuple<
				RendererComponent*,
				MeshComponent*,
				LightAffectedComponent*
				>
			> vec{};

			for (auto& entity : entitys)
			{
				auto* renderer = entity->get_component<RendererComponent>();
				auto* mesh = entity->get_component<MeshComponent>();
				auto* transform = entity->get_component<TransformComponent>();
				auto* affected = entity->get_component<LightAffectedComponent>();
				if (renderer && mesh && transform && affected)
				{
					if (!renderer->get_active())
					{
						continue;
					}

					if (!affected->has_light())
					{
						continue;
					}

					const auto flag = renderer->get_flag();
					if (
						flag == PipelineFlag::None ||
						flag == PipelineFlag::Lit
						)
					{
						vec.push_back(
							std::make_tuple(
								renderer,
								mesh,
								affected
							)
						);
					}
				}
			}

			if (vec.empty())
			{
				return;
			}

			/*
			LightComponentを作成して、Lightのバッファを設定などをしてもよいがMainLightのConstantBufferGroupを持ってもよい
			*/

			list_->get()->SetGraphicsRootSignature(root_->get());

			list_->get()->SetPipelineState(pipeline_->get());

			camera->set_view_port(list_->get());
			camera->set_buffer(
				0,
				list_->get()
			);
			
			auto* list = list_->get();

			for (auto& component : vec)
			{
				auto& [renderer, mesh, affected] = component;

				auto transform_item = static_cast<TransformItem*>(renderer->get_transform_item());
				transform_item->get_buffer()->get_current_instance()->set_constant_buffer(
					1,
					list
				);

				auto data = renderer->get_buffer();
				data->get_current_instance()->set_constant_buffer(
					2,
					list
				);

				for (auto& light : affected->get_lights())
				{
					if (auto value = light.lock())
					{
						value->get_buffer()->get_current_instance()->set_constant_buffer(
							3,
							list
						);
					}
				}

				mesh->get_mesh()->draw(list);
			}
		}

		private:

			Vector3 main_light{};

	};

}