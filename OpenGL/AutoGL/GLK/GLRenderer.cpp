#include "StdAfx.h"
#include "GLRenderer.h"
#include "GL\gl.h"
#include "GL\glu.h"
#include "GL\glaux.h"
#include "GL\glut.h"
#include "DImage.h"
//#pragma comment(lib, "GL\\glut32.lib")

CGLRenderer::CGLRenderer(void)
{
	angle_h = 0;
	angle_v = 0;
	camZoom = 1.0f;
}

CGLRenderer::~CGLRenderer(void)
{
}

bool CGLRenderer::CreateGLContext(CDC* pDC)
{
	PIXELFORMATDESCRIPTOR pfd;
	memset(&pfd, 0, sizeof(PIXELFORMATDESCRIPTOR));
	pfd.nSize = sizeof(PIXELFORMATDESCRIPTOR);
	pfd.nVersion = 1;
	pfd.dwFlags = PFD_DOUBLEBUFFER | PFD_SUPPORT_OPENGL | PFD_DRAW_TO_WINDOW;
	pfd.iPixelType = PFD_TYPE_RGBA;
	pfd.cColorBits = 32;
	pfd.cDepthBits = 24;
	pfd.iLayerType = PFD_MAIN_PLANE;

	int nPixelFormat = ChoosePixelFormat(pDC->m_hDC, &pfd);

	if (nPixelFormat == 0) return false;

	BOOL bResult = SetPixelFormat(pDC->m_hDC, nPixelFormat, &pfd);

	if (!bResult) return false;

	m_hrc = wglCreateContext(pDC->m_hDC);

	if (!m_hrc) return false;

	return true;
}

void CGLRenderer::PrepareScene(CDC* pDC)
{
	wglMakeCurrent(pDC->m_hDC, m_hrc);
	//---------------------------------
	glClearColor(0.6, 0.8, 0.9, 1.0);
	glEnable(GL_DEPTH_TEST);
	//---------------------------------
	wglMakeCurrent(NULL, NULL);
}

void CGLRenderer::DrawScene(CDC* pDC)
{
	wglMakeCurrent(pDC->m_hDC, m_hrc);
	//---------------------------------
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();

	glRotatef(angle_h, .0, 0, 1.0);
	glRotatef(-angle_v, 0, 1.0, .0);
	glScalef(camZoom, camZoom, camZoom);

	DrawAxis();

	glPushMatrix();

	glColor3f(1, 1, 1);
	glTranslatef(0, -0.2, 0);
	DrawGround(5);
	glPopMatrix();
	glPushMatrix();

	glTranslatef(0, -0.2, 0);

	glColor3f(1.0, 1.0, 1.0);
	DrawKamion();
	glPopMatrix();

	glPushMatrix();
	glTranslatef(0.3, 0.5, 0);
	glRotatef(90, -1.0, 0.0, 0.0);
	glRotatef(180, 0.0, 0.0, 1.0);
	glScalef(1.5, 1, 1);
	DrawSferu(0.2, 8, 16);
	glPopMatrix();

	glFlush();
	//---------------------------------
	SwapBuffers(pDC->m_hDC);
	wglMakeCurrent(NULL, NULL);
}

void CGLRenderer::Reshape(CDC* pDC, int w, int h)
{
	wglMakeCurrent(pDC->m_hDC, m_hrc);
	//---------------------------------
	glViewport(0, 0, (GLsizei)w, (GLsizei)h);
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	gluPerspective(40, (double)w / (double)h, 1, 100);
	gluLookAt(5.0, 5.0, 4.0, 0.0, 1.0, 0.0, 0.0, 1.0, 0.0);
	glMatrixMode(GL_MODELVIEW);
	//---------------------------------
	wglMakeCurrent(NULL, NULL);
}

void CGLRenderer::DestroyScene(CDC* pDC)
{
	wglMakeCurrent(pDC->m_hDC, m_hrc);
	// ... 
	wglMakeCurrent(NULL, NULL);
	if (m_hrc)
	{
		wglDeleteContext(m_hrc);
		m_hrc = NULL;
	}
}

void CGLRenderer::SetAngles(float h, float v)
{
	angle_h = v;
	angle_v = h;
}

void CGLRenderer::DrawGround(int wh)
{

	glEnable(GL_TEXTURE_2D);

	UINT texID = LoadTexture("C:\\Users\\ilici\\Desktop\\GitRepos\\CGraphics\\OpenGL\\AutoGL\\trava.jpg");
	glBindTexture(GL_TEXTURE_2D, texID);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

	glBegin(GL_QUADS);

	glTexCoord2f(0.0f, 2.0f); glVertex3f(-wh / 2, 0, -wh / 2);
	glTexCoord2f(2.0f, 2.0f); glVertex3f(-wh / 2, 0, wh / 2);
	glTexCoord2f(2.0f, 0.0f); glVertex3f(wh / 2, 0, wh / 2);
	glTexCoord2f(0.0f, 0.0f); glVertex3f(wh / 2, 0, -wh / 2);

	glEnd();

	glDisable(GL_TEXTURE_2D);
}

UINT CGLRenderer::LoadTexture(char* fileName)
{
	UINT texID;
	DImage img;
	img.Load(CString(fileName));
	glPixelStorei(GL_UNPACK_ALIGNMENT, 4);
	glGenTextures(1, &texID);
	glBindTexture(GL_TEXTURE_2D, texID);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER,
		GL_LINEAR_MIPMAP_LINEAR);
	glTexEnvf(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
	gluBuild2DMipmaps(
		GL_TEXTURE_2D,
		GL_RGBA,                  // internal format
		img.Width(),
		img.Height(),
		GL_RGBA,              // format of source data
		GL_UNSIGNED_BYTE,
		img.GetDIBBits()
	);
	/*glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, img.Width(), img.Height(), 0,
	GL_BGRA_EXT, GL_UNSIGNED_BYTE, img.GetDIBBits());*/
	return texID;
}

void CGLRenderer::DrawKamion()
{

	glTranslatef(0, 0.2, 0.2);
	DrawStranica();
	glTranslatef(0, 0, -0.4);
	DrawStranica();
}

void CGLRenderer::DrawStranica()
{
	glColor3f(1.0, 1.0, 1.0);

	glEnable(GL_TEXTURE_2D);
	UINT texID = LoadTexture("C:\\Users\\ilici\\Desktop\\GitRepos\\CGraphics\\OpenGL\\AutoGL\\canvas.png");
	glBindTexture(GL_TEXTURE_2D, texID);

	// |
	// |
	// |
	// |
	// |

	glBegin(GL_QUADS);
	glVertex3f(-0.65, 0.0, 0.0);
	glVertex3f(-0.55, 0.0, 0.0);
	glVertex3f(-0.55, 0.5, 0.0);
	glVertex3f(-0.65, 0.5, 0.0);
	glEnd();

	//   /|
	//	/ |

	glBegin(GL_TRIANGLES);
	glVertex3f(-0.45, 0.5, 0.0);
	glVertex3f(-0.65, 0.5, 0.0);
	glVertex3f(-0.45, 0.7, 0.0);
	glEnd();

	// ||
	// ||
	// ||
	// ||
	// ||

	glBegin(GL_QUADS);
	glVertex3f(-0.45, 0.7, 0.0);
	glVertex3f(-0.25, 0.7, 0.0);
	glVertex3f(-0.25, 0.2, 0.0);
	glVertex3f(-0.45, 0.2, 0.0);
	glEnd();

	// |
	// |
	// |

	glBegin(GL_QUADS);
	glVertex3f(-0.55, 0.5, 0.0);
	glVertex3f(-0.45, 0.5, 0.0);
	glVertex3f(-0.45, 0.2, 0.0);
	glVertex3f(-0.55, 0.2, 0.0);
	glEnd();

	// /
	glBegin(GL_TRIANGLES);
	glVertex3f(-0.55, 0.1, 0.0);
	glVertex3f(-0.55, 0.2, 0.0);
	glVertex3f(-0.45, 0.2, 0.0);
	glEnd();

	/* \ */
	glBegin(GL_TRIANGLES);
	glVertex3f(-0.35, 0.2, 0.0);
	glVertex3f(-0.25, 0.2, 0.0);
	glVertex3f(-0.25, 0.1, 0.0);
	glEnd();

	// ---------
	glBegin(GL_QUADS);
	glVertex3f(-0.25, 0.3, 0.0);
	glVertex3f(0.65, 0.3, 0.0);
	glVertex3f(0.65, 0.2, 0.0);
	glVertex3f(-0.25, 0.2, 0.0);
	glEnd();

	// ---------
	glBegin(GL_QUADS);
	glVertex3f(-0.25, 0.2, 0.0);
	glVertex3f(-0.05, 0.2, 0.0);
	glVertex3f(-0.05, 0.0, 0.0);
	glVertex3f(-0.25, 0.0, 0.0);
	glEnd();

	/* / */
	glBegin(GL_TRIANGLES);
	glVertex3f(-0.05, 0.1, 0.0);
	glVertex3f(-0.05, 0.2, 0.0);
	glVertex3f(0.05, 0.2, 0.0);
	glEnd();


	//1.0  0.5
	//2.0  0.375
	//1.1  0.5625
	//2.1  0.3125
	/* \ */
	glBegin(GL_TRIANGLES);
	glTexCoord2f(0.5, 0.3125); glVertex3f(0.15, 0.2, 0.0); //01
	glTexCoord2f(0.5625, 0.3125); glVertex3f(0.25, 0.2, 0.0); //11
	glTexCoord2f(0.5625, 0.375); glVertex3f(0.25, 0.1, 0.0); //10
	glEnd();

	// ---------
	//1.0  0.5625
	//2.0  0.4375
	//1.1  0.8125
	//2.1  0.3125
	glBegin(GL_QUADS);
	glTexCoord2f(0.5625, 0.3125); glVertex3f(0.25, 0.2, 0.0); //01 
	glTexCoord2f(0.8125, 0.3125); glVertex3f(0.65, 0.2, 0.0); //11
	glTexCoord2f(0.8125, 0.4375); glVertex3f(0.65, 0.0, 0.0); //10
	glTexCoord2f(0.5625, 0.4375); glVertex3f(0.25, 0.0, 0.0); //00
	glEnd();

	glDisable(GL_TEXTURE_2D);


}


void CGLRenderer::DrawAxis()
{
	glLineWidth(2.0);

	glBegin(GL_LINES);

	glColor3f(1.0, 0.0, 0.0);
	glVertex3f(0.0, 0.0, 0.0);
	glVertex3f(3.0, 0.0, 0.0);

	glColor3f(0.0, 1.0, 0.0);
	glVertex3f(0.0, 0.0, 0.0);
	glVertex3f(0.0, 3.0, 0.0);

	glColor3f(0.0, 0.0, 1.0);
	glVertex3f(0.0, 0.0, 0.0);
	glVertex3f(0.0, 0.0, 3.0);

	glEnd();
}

void CGLRenderer::DrawSferu(double r, int segmentX, int segmentY)
{
	glColor3f(1, 1, 1);
	glEnable(GL_TEXTURE_2D);

	UINT texID = LoadTexture("C:\\Users\\ilici\\Desktop\\GitRepos\\CGraphics\\OpenGL\\AutoGL\\canvas.png");
	glBindTexture(GL_TEXTURE_2D, texID);

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
	const float vMin = 1.0f; 
	const float vMax = 0.5f; 


	for (int i = 0; i < segmentX; ++i)  // note: <, not <=
	{
	
		double phi0 = 3.1415926535 * ((double)i / segmentX - 0.5);
		double phi1 = 3.1415926535 * ((double)(i + 1) / segmentX - 0.5);

		double zr0 = cos(phi0), z0 = sin(phi0);
		double zr1 = cos(phi1), z1 = sin(phi1);

		glBegin(GL_QUAD_STRIP);
		for (int j = 0; j <= segmentY; ++j)
		{
			double theta = 2.0 * 3.1415926535 * (double)j / segmentY;
			double x = cos(theta), y = sin(theta);

			float u = (float)j / segmentY;
			float v0 = (vMin + (float)i / segmentX * (vMax - vMin));
			float v1 =  (vMin + (float)(i + 1) / segmentX * (vMax - vMin));

			glNormal3f((float)(x * zr0), (float)(y * zr0), (float)z0);
			glTexCoord2f(u, v0);
			glVertex3f((float)(r * x * zr0), (float)(r * y * zr0), (float)(r * z0));

			glNormal3f((float)(x * zr1), (float)(y * zr1), (float)z1);
			glTexCoord2f(u, v1);
			glVertex3f((float)(r * x * zr1), (float)(r * y * zr1), (float)(r * z1));
		}
		glEnd();
	}

	glDisable(GL_TEXTURE_2D);
}


