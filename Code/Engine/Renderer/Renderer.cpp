#include "Engine/Renderer/Renderer.hpp"
#include "Engine/Renderer/Camera.hpp"
#include "Engine/Core/Engine.hpp"
#include "Engine/Core/Vertex.hpp"
#include "ThirdParty/stb/stb_image.h"

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <gl/gl.h> 
#include <vector>
#pragma comment( lib, "opengl32" ) 


//-----------------------------------------------------------------------------------------------
HGLRC m_apiRenderingContext = nullptr;
//HDC m_displayContext = nullptr;	// ...becomes void* Window::m_displayContext

//-----------------------------------------------------------------------------------------------
Renderer::Renderer( RenderConfig const& config )
	: m_config( config )
{

}

//-----------------------------------------------------------------------------------------------
Renderer::~Renderer()
{

}

//-----------------------------------------------------------------------------------------------
void Renderer::Startup()
{
	CreateRenderingContext();
}

//-----------------------------------------------------------------------------------------------
void Renderer::Shutdown()
{

}

//-----------------------------------------------------------------------------------------------
void Renderer::BeginFrame()
{

}

//-----------------------------------------------------------------------------------------------
void Renderer::EndFrame()
{
	// "Present" the back buffer by swapping the front (visible) and back (working) screen buffers
	HDC displayDeviceContext = static_cast<HDC>( g_engine->m_window->m_displayDeviceContext );
	SwapBuffers( displayDeviceContext ); // Noe: call this only once at the very end of each frame
}

//-----------------------------------------------------------------------------------------------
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

//-----------------------------------------------------------------------------------------------
void Renderer::ClearScreen( Rgba8 const& clearColor)
{
	glClearColor( clearColor.r, clearColor.g, clearColor.b, clearColor.a ); // Note; glClearColor takes colors as floats in [0,1], not bytes in [0,255]
	glClear( GL_COLOR_BUFFER_BIT ); // ALWAYS clear the screen at the top of each frame's Render()!
}

//-----------------------------------------------------------------------------------------------
void Renderer::BeginCamera( Camera const& camera)
{
	glLoadIdentity();
	glOrtho( camera.GetOrthoBottomLeft().x , camera.GetOrthoTopRight().x, camera.GetOrthoBottomLeft().y, camera.GetOrthoTopRight().y, 0.f, 1.f); // arguments are: xLeft, xRight, yBottom, yTop, zNear, zFar
}

//-----------------------------------------------------------------------------------------------
void Renderer::EndCamera([[maybe_unused]] Camera const& camera)
{

}

//-----------------------------------------------------------------------------------------------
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
}

//-----------------------------------------------------------------------------------------------
void Renderer::DrawVertexArray( std::vector<Vertex> const& verts )
{
	DrawVertexArray( static_cast<int>( verts.size() ), verts.data() );
}


