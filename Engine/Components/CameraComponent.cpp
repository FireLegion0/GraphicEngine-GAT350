#include "pch.h"
#include "CameraComponent.h"
#include "Framework/Actor.h"
#include "Core/Factory.h"
#include "Engine.h"

namespace nu
{
	FACTORY_REGISTER(CameraComponent)

	void CameraComponent::Start()
	{
		if (m_aspectRatio == 0.0f)
		{
			m_aspectRatio = Engine::Get().GetRenderer().GetWidth() / static_cast<float>(Engine::Get().GetRenderer().GetHeight());
		}
	}

	void CameraComponent::Update(float dt)
	{
		glm::vec3 forward = m_owner->GetTransform().Forward();
		glm::vec3 up = m_owner->GetTransform().Up();

		m_view = glm::lookAtRH(m_owner->GetTransform().position, m_owner->GetTransform().position + forward, up);

		if (m_projectionType == ProjectionType::Perspective)
		{
			m_projection = glm::perspectiveRH_ZO(glm::radians(m_fov), m_aspectRatio, m_near, m_far);
		}
		else if (m_projectionType == ProjectionType::Orthographic)
		{
			float halfheight = m_size * 0.5f;
			float halfwidth = halfheight * m_aspectRatio;

			m_projection = glm::orthoRH_ZO(-halfwidth, halfwidth, -halfheight, halfheight, m_near, m_far);
		}
	}

	void CameraComponent::Draw(const Renderer& renderer)
	{

	}

	void CameraComponent::Read(const json::value_t& value)
	{
		RendererComponent::Read(value);

		JSON_READ_NAME_REQ(value, "fov", m_fov);
		JSON_READ_NAME_REQ(value, "near_plane", m_near);
		JSON_READ_NAME_REQ(value, "far_plane", m_far);
		JSON_READ_NAME_REQ(value, "aspect_ratio", m_aspectRatio);
	}

	void CameraComponent::UpdateGui()
	{
		ImGui::Combo("Projection", (int*)& m_projectionType, "Perspective\0Orthographic\0");
		if (m_projectionType == ProjectionType::Perspective)
		{
			ImGui::DragFloat("FCV", &m_fov, 0.1f);
		}
		if (m_projectionType == ProjectionType::Orthographic)
		{
			ImGui::DragFloat("Size", &m_size, 0.1f);
		}

		ImGui::DragFloat("Near Plane", &m_near, 0.1f);
		ImGui::DragFloat("Far Plane", &m_far, 0.1f);
		ImGui::DragFloat("Aspect Ratio", &m_aspectRatio, 0.1f);
	}
}