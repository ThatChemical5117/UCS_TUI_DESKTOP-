#include "Core/Interface/Application.h"

bool Application::ApplicationShouldClose() { return m_shouldAppClose; }

void Application::Start()
{
	Init();

	while(!ApplicationShouldClose())	
	{
		Run();
	};

	CleanUp();
}

void Application::Close()
{
	m_shouldAppClose = true;
};
