#include "Engine/Window/DearImGui.hpp"
#include "Engine/Core/Engine.hpp"
#include "ThirdParty/DearImGui/imgui.h"
#include "ThirdParty/DearImGui/imgui_impl_win32.h"
#include "ThirdParty/DearImGui/imgui_impl_dx11.h"

//-----------------------------------------------------------------------------------------------
DearImGui::DearImGui( DearImGUIConfig config )
	: m_config( config )
{

}

//-----------------------------------------------------------------------------------------------
void DearImGui::Startup()
{
	// Setup Dear ImGui context
	IMGUI_CHECKVERSION();
	ImGui::CreateContext();
	ImGuiIO& io = ImGui::GetIO();
	io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;     // Enable Keyboard Controls
	io.ConfigFlags |= ImGuiConfigFlags_NavEnableGamepad;      // Enable Gamepad Controls
	io.IniFilename = nullptr;

	// Setup Platform/Renderer backends
	ImGui_ImplWin32_Init( g_engine->m_window->m_windowHandle );
	ImGui_ImplDX11_Init( g_engine->m_render->m_device, g_engine->m_render->m_deviceContext );
}

//-----------------------------------------------------------------------------------------------
void DearImGui::Shutdown()
{
	ImGui_ImplDX11_Shutdown();
	ImGui_ImplWin32_Shutdown();
	ImGui::DestroyContext();
}

//-----------------------------------------------------------------------------------------------
void DearImGui::BeginFrame()
{
	// (Your code process and dispatch Win32 messages)
	// Start the Dear ImGui frame
	ImGui_ImplDX11_NewFrame();
	ImGui_ImplWin32_NewFrame();
	ImGui::NewFrame();	
}

//-----------------------------------------------------------------------------------------------
void DearImGui::EndFrame()
{
	// Rendering
	// (Your code clears your framebuffer, renders your other stuff etc.)
	ImGui::Render();
	ImGui_ImplDX11_RenderDrawData( ImGui::GetDrawData() );
	// (Your code calls swapchain's Present() function)
}