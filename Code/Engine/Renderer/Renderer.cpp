#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <gl/gl.h> 
#pragma comment( lib, "opengl32" ) 

#include "Engine/Renderer/Renderer.hpp"
#include "Engine/Renderer/Camera.hpp"
#include "Engine/Core/Vertex.hpp"

HGLRC m_apiRenderingContext = nullptr;
//HDC m_displayContext = nullptr;	// ...becomes void* Window::m_displayContext

void Renderer::Startup()
{
	CreateRenderingContext();
}

void Renderer::Shutdown()
{

}

void Renderer::BeginFrame()
{

}

void Renderer::EndFrame()
{

}

void Renderer::CreateRenderingContext()
{
	// Creates an OpenGL rendering context (RC) and binds it to the current window's device context (DC)
	PIXELFORMATDESCRIPTOR pixelFormatDescriptor;
	memset(&pixelFormatDescriptor, 0, sizeof(pixelFormatDescriptor));
	pixelFormatDescriptor.nSize = sizeof(pixelFormatDescriptor);
	pixelFormatDescriptor.nVersion = 1;
	pixelFormatDescriptor.dwFlags = PFD_DRAW_TO_WINDOW | PFD_SUPPORT_OPENGL | PFD_DOUBLEBUFFER;
	pixelFormatDescriptor.iPixelType = PFD_TYPE_RGBA;
	pixelFormatDescriptor.cColorBits = 24;
	pixelFormatDescriptor.cDepthBits = 24;
	pixelFormatDescriptor.cAccumBits = 0;
	pixelFormatDescriptor.cStencilBits = 8;

	HWND windowHandle = ::GetActiveWindow();
	HDC displayDeviceContext = GetDC( windowHandle );

	// These two OpenGL-like functions (wglCreateContext and wglMakeCurrent) will remain here for now.
	int pixelFormatCode = ChoosePixelFormat(displayDeviceContext, &pixelFormatDescriptor);
	SetPixelFormat(displayDeviceContext, pixelFormatCode, &pixelFormatDescriptor);
	m_apiRenderingContext = wglCreateContext(displayDeviceContext);
	wglMakeCurrent(displayDeviceContext, m_apiRenderingContext);

	// #SD1ToDo: move all OpenGL functions (including those below) to Renderer.cpp (only!)
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
}

void Renderer::ClearScreen( Rgba8 const& clearColor)
{
	glClearColor( clearColor.r, clearColor.g, clearColor.b, clearColor.a ); // Note; glClearColor takes colors as floats in [0,1], not bytes in [0,255]
	glClear( GL_COLOR_BUFFER_BIT ); // ALWAYS clear the screen at the top of each frame's Render()!
}

void Renderer::BeginCamera( Camera const& camera)
{
	glLoadIdentity();
	glOrtho( camera.GetOrthoBottomLeft().x , camera.GetOrthoTopRight().x, camera.GetOrthoBottomLeft().y, camera.GetOrthoTopRight().y, 0.f, 1.f); // arguments are: xLeft, xRight, yBottom, yTop, zNear, zFar
}

void Renderer::EndCamera([[maybe_unused]] Camera const& camera)
{

}

void Renderer::DrawVertexArray(int numVertexes, Vertex const* vertexes)
{
	glBegin(GL_TRIANGLES);
	for (int i = 0; i < numVertexes; ++i)
	{
		Vertex const& vert = vertexes[i];
		glColor4ub(vert.m_color.r, vert.m_color.g, vert.m_color.b, vert.m_color.a);
		glTexCoord2f(vert.m_uvTexCoords.x, vert.m_uvTexCoords.y);
		glVertex2f(vert.m_pos.x, vert.m_pos.y);
	}
	glEnd(); // GL_TRIANGLES

	/*
	glBegin(GL_TRIANGLES);
	{
		// First triangle (3 vertexes, each preceded by a color)
		glColor4ub(255, 255, 255, 255);
		glTexCoord2f(0.f, 0.f);
		glVertex2f(0.4f + (g_app->m_ship1->m_position.x / 10.f), 3.f);

		glColor4ub(0, 0, 0, 255);
		glTexCoord2f(0.f, 0.f);
		glVertex2f(-0.2f + (g_app->m_ship1->m_position.x / 10.f), 3.2f);

		glColor4ub(0, 127, 255, 255);
		glTexCoord2f(0.f, 0.f);
		glVertex2f(-0.2f + (g_app->m_ship1->m_position.x / 10.f), 2.8f);

		// Second triangle (3 vertexes, each preceded by a color)
		glColor4ub(255, 255, 255, 255);
		glTexCoord2f(0.f, 0.f);
		glVertex2f(0.4f + (g_app->m_ship2->m_position.x / 10.f), 5.f);

		glColor4ub(0, 0, 0, 255);
		glTexCoord2f(0.f, 0.f);
		glVertex2f(-0.2f + (g_app->m_ship2->m_position.x / 10.f), 5.2f);

		glColor4ub(0, 127, 255, 255);
		glTexCoord2f(0.f, 0.f);
		glVertex2f(-0.2f + (g_app->m_ship2->m_position.x / 10.f), 4.8f);

		// Third triangle (3 vertexes, each preceded by a color)
		glColor4ub(255, 255, 255, 255);
		glTexCoord2f(0.f, 0.f);
		glVertex2f(0.4f + (g_app->m_ship3->m_position.x / 10.f), 7.f);

		glColor4ub(0, 0, 0, 255);
		glTexCoord2f(0.f, 0.f);
		glVertex2f(-0.2f + (g_app->m_ship3->m_position.x / 10.f), 7.2f);

		glColor4ub(0, 127, 255, 255);
		glTexCoord2f(0.f, 0.f);
		glVertex2f(-0.2f + (g_app->m_ship3->m_position.x / 10.f), 6.8f);
	}

	glEnd();
	*/
}

