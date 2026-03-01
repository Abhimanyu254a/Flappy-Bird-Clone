//#include "Shunya.h"
//#include "GameLayer.h"
//#include "Random.h"
//#include <imgui.h>
//
//#include <glm/gtc/matrix_transform.hpp>
//#include <glm/gtc/type_ptr.hpp>
//
//using namespace Shunya;
//
//
//GameLayer::GameLayer()
//	:Layer("GameLayer")
//{
//	auto& window = Application::Get().GetWindow();
//	CreateCamera(window.GetBreadth(), window.GetHeight());
//
//	Random::Random::Init();
//
//}
//void GameLayer::OnAttach()
//{
//	m_Level.Init();
//
//	ImGuiIO io = ImGui::GetIO();
//
//}
//void GameLayer::OnDetch()
//{
//
//}
//void GameLayer::OnEvent(Shunya::Event& e)
//{
//    Shunya::EventDispatcher dispatcher(e);
//
//    dispatcher.Dispatch<Shunya::WindowResizeEvent>(
//        SHUNYA_BIND(GameLayer::OnWindowResize));
//
//    dispatcher.Dispatch<Shunya::MouseButtonPressedEvent>(
//        SHUNYA_BIND(GameLayer::OnMouseButtonPressed));
//    
//    
//}
//bool GameLayer::OnMouseButtonPressed(Shunya::MouseButtonEvent& e)
//{
//    // Temporary implementation
//    return false;
//}
//void GameLayer::OnImGuiRender()
//{
//    // Score HUD
//    switch (m_State)
//    {
//    case GameState::Play:
//    {
//        uint32_t score = m_Level.GetPlayer().GetScore();
//        std::string scoreStr = std::to_string(score);
//
//        ImGui::GetForegroundDrawList()->AddText(
//            m_Font, 48.0f,
//            ImGui::GetMainViewport()->Pos,
//            0xffffffff,
//            scoreStr.c_str()
//        );
//        break;
//    }
//
//    case GameState::MainMenu:
//    {
//        auto pos = ImGui::GetMainViewport()->GetCenter();
//        ImGui::SetNextWindowPos(pos, ImGuiCond_Always, { 0.5f, 0.5f });
//        ImGui::Begin("##menu", nullptr,
//            ImGuiWindowFlags_NoDecoration |
//            ImGuiWindowFlags_NoBackground);
//        ImGui::Text("Press SPACE to Play!");
//        ImGui::End();
//        break;
//    }
//
//    case GameState::GameOver:
//    {
//        auto pos = ImGui::GetMainViewport()->GetCenter();
//        ImGui::SetNextWindowPos(pos, ImGuiCond_Always, { 0.5f, 0.5f });
//        ImGui::Begin("##gameover", nullptr,
//            ImGuiWindowFlags_NoDecoration |
//            ImGuiWindowFlags_NoBackground);
//        ImGui::Text("You Died!");
//        ImGui::Text("Press SPACE to Retry");
//        ImGui::End();
//        break;
//    }
//    }
//}
//void GameLayer::OnUpdate(Shunya::Timestamp ts)
//{
//	m_Time += ts.GetSeconds();
//	if ((int)(m_Time * 10.0f) % 8 > 4)
//		m_Blink = !m_Blink;
//	if (m_Level.IsGameOver())
//		m_State = GameState::GameOver;
//
//	const auto& playerPos = m_Level.GetPlayer().GetPosition();
//	m_Camera->SetPosition({ playerPos.x,playerPos.y,0.0f });
//
//	switch (m_State)
//	{
//		case GameState::Play:
//		{
//			m_Level.OnUpdate(ts);
//			break;
//		}
//
//	}
//
//	Shunya::RendererCommand::SetClearColor({ 0.0f,0.0f,0.0f,1 });
//	Shunya::RendererCommand::Clear();
//
//	Shunya::Renderer2D::BeginScene(*m_Camera);
//	m_Level.OnRender();
//	Shunya::Renderer2D::EndScene();
//
//}
//
//
//
//bool GameLayer::OnWindowResize(Shunya::WindowResizeEvent & e)
//{
//	GameLayer::CreateCamera(e.GetBreadth(), e.GetLength());
//	return false;
//}
//
//void GameLayer::CreateCamera(uint32_t breadth, uint32_t height)
//{
//	float aspectRatio = (float)breadth / (float)height;
//
//	float camBreadth = 8.0f;
//	float bottom = -camBreadth;
//	float top = camBreadth;
//	float left = bottom * aspectRatio;
//	float right = top * aspectRatio;
//
//	m_Camera = CreateScope<OrthographicCamera>(left, right, bottom, top); 
//}  







#include "GameLayer.h"
#include <imgui.h>

#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

using namespace Shunya;

GameLayer::GameLayer()
	: Layer("GameLayer")
{
	auto& window = Application::Get().GetWindow();
	CreateCamera(window.GetBreadth(), window.GetHeight());

	Random::Init();
}

void GameLayer::OnAttach()
{
	m_Level.Init();

	ImGuiIO io = ImGui::GetIO();
	m_Font = io.Fonts->AddFontFromFileTTF("assets/OpenSans-Regular.ttf", 120.0f);
}

void GameLayer::OnDetch()
{
}

void GameLayer::OnUpdate(Shunya::Timestamp ts)
{
	m_Time += ts.GetSeconds();
	if ((int)(m_Time * 10.0f) % 8 > 4)
		m_Blink = !m_Blink;

	if (m_Level.IsGameOver())
		m_State = GameState::GameOver;

	const auto& playerPos = m_Level.GetPlayer().GetPosition();
	m_Camera->SetPosition({ playerPos.x, playerPos.y, 0.0f });

	switch (m_State)
	{
	case GameState::Play:
	{
		m_Level.OnUpdate(ts);
		break;
	}
	}

	// Render
	Shunya::RendererCommand::SetClearColor({ 0.0f, 0.0f, 0.0f, 1 });
	Shunya::RendererCommand::Clear();

	Shunya::Renderer2D::BeginScene(*m_Camera);
	m_Level.OnRender();
	Shunya::Renderer2D::EndScene();
}

void GameLayer::OnImGuiRender()
{
	//ImGui::Begin("Settings");
	//m_Level.OnImGuiRender();
	//ImGui::End();

	// UI?

	switch (m_State)
	{
	case GameState::Play:
	{
		uint32_t playerScore = m_Level.GetPlayer().GetScore();
		std::string scoreStr = std::string("Score: ") + std::to_string(playerScore);
		ImGui::GetForegroundDrawList()->AddText(m_Font, 48.0f, ImGui::GetWindowPos(), 0xffffffff, scoreStr.c_str());
		break;
	}
	case GameState::MainMenu:
	{
		auto pos = ImGui::GetWindowPos();
		auto width = Application::Get().GetWindow().GetBreadth();
		auto height = Application::Get().GetWindow().GetHeight();
		pos.x += width * 0.5f - 300.0f;
		pos.y += 50.0f;
		if (m_Blink)
			ImGui::GetForegroundDrawList()->AddText(m_Font, 120.0f, pos, 0xffffffff, "Click to Play!");
		break;
	}
	case GameState::GameOver:
	{
		auto pos = ImGui::GetWindowPos();
		auto width = Application::Get().GetWindow().GetBreadth();
		auto height = Application::Get().GetWindow().GetHeight();
		pos.x += width * 0.5f - 300.0f;
		pos.y += 50.0f;
		if (m_Blink)
			ImGui::GetForegroundDrawList()->AddText(m_Font, 120.0f, pos, 0xffffffff, "Click to Play!");

		pos.x += 200.0f;
		pos.y += 150.0f;
		uint32_t playerScore = m_Level.GetPlayer().GetScore();
		std::string scoreStr = std::string("Score: ") + std::to_string(playerScore);
		ImGui::GetForegroundDrawList()->AddText(m_Font, 48.0f, pos, 0xffffffff, scoreStr.c_str());
		break;
	}
	}
}

void GameLayer::OnEvent(Shunya::Event& e)
{
	EventDispatcher dispatcher(e);
	dispatcher.Dispatch<WindowResizeEvent>(SHUNYA_BIND(GameLayer::OnWindowResize));
	dispatcher.Dispatch<MouseButtonPressedEvent>(SHUNYA_BIND(GameLayer::OnMouseButtonPressed));
}

bool GameLayer::OnMouseButtonPressed(Shunya::MouseButtonEvent& e)
{
	if (m_State == GameState::GameOver)
		m_Level.Reset();

	m_State = GameState::Play;
	return false;
}


bool GameLayer::OnWindowResize(Shunya::WindowResizeEvent& e)
{
	CreateCamera(e.GetBreadth(), e.GetLength());
	return false;
}

void GameLayer::CreateCamera(uint32_t width, uint32_t height)
{
	float aspectRatio = (float)width / (float)height;

	float camWidth = 8.0f;
	float bottom = -camWidth;
	float top = camWidth;
	float left = bottom * aspectRatio;
	float right = top * aspectRatio;
	m_Camera = CreateScope<OrthographicCamera>(left, right, bottom, top);
}