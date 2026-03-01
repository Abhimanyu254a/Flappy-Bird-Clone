#pragma once
#include "Shunya.h"
#include "Level.h"
#include "imgui.h"



class GameLayer : public Shunya::Layer
{
public:
	GameLayer();
	virtual ~GameLayer() = default;
	
	virtual void OnAttach() override;
	virtual void OnDetch() override;

	void OnUpdate(Shunya::Timestamp ts) override;
	virtual void OnImGuiRender() override;
	void OnEvent(Shunya::Event& e) override;
	bool OnMouseButtonPressed(Shunya::MouseButtonEvent& e);
	bool OnWindowResize(Shunya::WindowResizeEvent& e);

private:
	void CreateCamera(uint32_t breadth, uint32_t length);
private:
	Shunya::Scope<Shunya::OrthographicCamera> m_Camera;
	Level m_Level;
	ImFont* m_Font;
	float m_Time = 0.0f;
	bool m_Blink = false;

	enum class GameState
	{
		Play = 0, MainMenu = 1, GameOver = 2
	};

	GameState m_State = GameState::MainMenu;
};