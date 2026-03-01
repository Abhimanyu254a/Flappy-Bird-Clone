#include <Shunya.h>
#include <Core/EntryPoint.h>
#include "Core/openGL/OpenGLShader.h"
#include <imgui.h>
#include "Core/Core.h"

#include "Core/imGui/imguiLayer.h"
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "Sandbox2D.h"
#include "GameLayer.h"

class PlayGround : public Shunya::Application
{
public:
    PlayGround()
    {
        //PushLayer(new ExampleLayer());
        //PushLayer(new Sandbox2D());

        PushLayer(new GameLayer());
    }
    ~PlayGround()
    {
    }
};

Shunya::Application* Shunya::CreateApplication()
{
    return new PlayGround();
}