#include "StdAfx.h"
#include "GLRenderer.h"
#include "GL\gl.h"
#include "GL\glu.h"
#include "GL\glaux.h"
#include "GL\glut.h"
#include "DImage.h"
//#pragma comment(lib, "GL\\glut32.lib")

#define PI 3.141592653589793

CGLRenderer::CGLRenderer(void)
{
	lookAngleV = 0;
	lookAngleH = 0;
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
	glClearColor(0.3, 0.3, 0.7, 1);

	glEnable(GL_DEPTH_TEST);
	texSpider = LoadTexture("C:\\Users\\ilici\\Desktop\\GitRepos\\CGraphics\\OpenGL\\PaukGL\\spider.png");
	texFront = LoadTexture("C:\\Users\\ilici\\Desktop\\GitRepos\\CGraphics\\OpenGL\\PaukGL\\front.jpg");
	texLeft = LoadTexture("C:\\Users\\ilici\\Desktop\\GitRepos\\CGraphics\\OpenGL\\PaukGL\\left.jpg");
	texRight = LoadTexture("C:\\Users\\ilici\\Desktop\\GitRepos\\CGraphics\\OpenGL\\PaukGL\\right.jpg");
	texBack = LoadTexture("C:\\Users\\ilici\\Desktop\\GitRepos\\CGraphics\\OpenGL\\PaukGL\\back.jpg");
	texTop = LoadTexture("C:\\Users\\ilici\\Desktop\\GitRepos\\CGraphics\\OpenGL\\PaukGL\\top.jpg");
	texBot = LoadTexture("C:\\Users\\ilici\\Desktop\\GitRepos\\CGraphics\\OpenGL\\PaukGL\\bot.jpg");

	//---------------------------------
	wglMakeCurrent(NULL, NULL);
}

void CGLRenderer::DrawScene(CDC* pDC)
{
	wglMakeCurrent(pDC->m_hDC, m_hrc);
	//---------------------------------
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	glLoadIdentity();


	double radH = lookAngleH * PI / 180.0;
	double radV = lookAngleV * PI / 180.0;
	double R = 50.0; // distance from center

	double x = R * cos(radV) * cos(radH);
	double y = R * sin(radV);
	double z = R * cos(radV) * sin(radH);

	gluLookAt(x, y, z, 0, 5, 0, 0, 1, 0);


	DrawAxes();
	DrawEnvCube(100);

	//DrawLeg();
	glRotatef(-90, 0, 1, 0);
	glTranslatef(0, -5, 0);
	DrawSpider();

	glFlush();
	SwapBuffers(pDC->m_hDC);
	//---------------------------------
	wglMakeCurrent(NULL, NULL);
}

void CGLRenderer::Reshape(CDC* pDC, int w, int h)
{
	wglMakeCurrent(pDC->m_hDC, m_hrc);
	//---------------------------------
	glViewport(0, 0, (GLsizei)w, (GLsizei)h);
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	gluPerspective(50, (double)w / (double)h, 0.1, 2000);
	glMatrixMode(GL_MODELVIEW);
	//---------------------------------
	wglMakeCurrent(NULL, NULL);
}

void CGLRenderer::DestroyScene(CDC* pDC)
{
	wglMakeCurrent(pDC->m_hDC, m_hrc);

	glDeleteTextures(1, &texBack);
	glDeleteTextures(1, &texFront);
	glDeleteTextures(1, &texBot);
	glDeleteTextures(1, &texLeft);
	glDeleteTextures(1, &texTop);
	glDeleteTextures(1, &texRight);
	glDeleteTextures(1, &texSpider);

	wglMakeCurrent(NULL, NULL);
	if (m_hrc)
	{
		wglDeleteContext(m_hrc);
		m_hrc = NULL;
	}
}

void CGLRenderer::DrawAxes() {

	glLineWidth(2.0);
	glDisable(GL_TEXTURE_2D);

	glBegin(GL_LINES);

	glColor3f(0, 0, 1);
	glVertex3f(0, 0, 0);
	glVertex3f(50, 0, 0);

	glColor3f(1, 0, 0);
	glVertex3f(0, 0, 0);
	glVertex3f(0, 0, 50);

	glColor3f(0, 1, 0);
	glVertex3f(0, 0, 0);
	glVertex3f(0, 50, 0);

	glEnd();
}

UINT CGLRenderer::LoadTexture(char* fileName) {
	UINT texID;
	DImage img;
	img.Load(CString(fileName));

	glPixelStorei(GL_UNPACK_ALIGNMENT, 4);
	glGenTextures(1, &texID);
	glBindTexture(GL_TEXTURE_2D, texID);

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP);

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);

	glTexEnvf(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);

	gluBuild2DMipmaps(GL_TEXTURE_2D, GL_RGBA, img.Width(), img.Height(), GL_BGRA_EXT, GL_UNSIGNED_BYTE, img.GetDIBBits());

	return texID;
}

void CGLRenderer::DrawEnvCube(double a) {

	double halfa = a / 2;
	glColor3f(1, 1, 1);

	glEnable(GL_TEXTURE_2D);

	// BOTTOM

	glBindTexture(GL_TEXTURE_2D, texBot);
	glBegin(GL_QUADS);

	glTexCoord2f(0.0, 1.0);
	glVertex3f(-halfa, 0, -halfa);

	glTexCoord2f(0.0, 0.0);
	glVertex3f(-halfa, 0, halfa);

	glTexCoord2f(1.0, 0.0);
	glVertex3f(halfa, 0, halfa);

	glTexCoord2f(1.0, 1.0);
	glVertex3f(halfa, 0, -halfa);

	glEnd();

	// FRONT
	glBindTexture(GL_TEXTURE_2D, texFront);
	glBegin(GL_QUADS);

	glTexCoord2f(0.0, 1.0);
	glVertex3f(-halfa, 0, -halfa);

	glTexCoord2f(1.0, 1.0);
	glVertex3f(halfa, 0, -halfa);

	glTexCoord2f(1.0, 0.0);
	glVertex3f(halfa, a, -halfa);

	glTexCoord2f(0.0, 0.0);
	glVertex3f(-halfa, a, -halfa);

	glEnd();

	// LEFT
	glBindTexture(GL_TEXTURE_2D, texLeft);
	glBegin(GL_QUADS);

	glTexCoord2f(0.0, 1.0);
	glVertex3f(-halfa, 0, halfa);

	glTexCoord2f(1.0, 1.0);
	glVertex3f(-halfa, 0, -halfa);

	glTexCoord2f(1.0, 0.0);
	glVertex3f(-halfa, a, -halfa);

	glTexCoord2f(0.0, 0.0);
	glVertex3f(-halfa, a, halfa);

	glEnd();

	// RIGHT
	glBindTexture(GL_TEXTURE_2D, texRight);
	glBegin(GL_QUADS);

	glTexCoord2f(1.0, 1.0);
	glVertex3f(halfa, 0, halfa);

	glTexCoord2f(0.0, 1.0);
	glVertex3f(halfa, 0, -halfa);

	glTexCoord2f(0.0, 0.0);
	glVertex3f(halfa, a, -halfa);

	glTexCoord2f(1.0, 0.0);
	glVertex3f(halfa, a, halfa);

	glEnd();

	// BACK
	glBindTexture(GL_TEXTURE_2D, texBack);
	glBegin(GL_QUADS);

	glTexCoord2f(0.0, 1.0);
	glVertex3f(halfa, 0, halfa);

	glTexCoord2f(1.0, 1.0);
	glVertex3f(-halfa, 0, halfa);

	glTexCoord2f(1.0, 0.0);
	glVertex3f(-halfa, a, halfa);

	glTexCoord2f(0.0, 0.0);
	glVertex3f(halfa, a, halfa);

	glEnd();

	// TOP
	glBindTexture(GL_TEXTURE_2D, texTop);
	glBegin(GL_QUADS);

	glTexCoord2f(0.0, 1.0);
	glVertex3f(-halfa, a, -halfa);

	glTexCoord2f(0.0, 0.0);
	glVertex3f(-halfa, a, halfa);

	glTexCoord2f(1.0, 0.0);
	glVertex3f(halfa, a, halfa);

	glTexCoord2f(1.0, 1.0);
	glVertex3f(halfa, a, -halfa);

	glEnd();


	glDisable(GL_TEXTURE_2D);
}

void CGLRenderer::DrawSphere(double r, int nSeg, double texU, double texV, double texR) {


	double ang1, ang2;
	double dAng1, dAng2;
	dAng1 = PI / (double)nSeg;
	dAng2 = 2 * PI / (double)nSeg;
	ang1 = -PI / 2;
	for (int i = 0; i <= nSeg; i++) {

		ang2 = 0;
		glBegin(GL_QUAD_STRIP);

		for (int j = 0; j <= nSeg; j++) {
			double x1 = r * cos(ang1) * cos(ang2);
			double y1 = r * sin(ang1);
			double z1 = r * cos(ang1) * sin(ang2);

			double x2 = r * cos(ang1 + dAng1) * cos(ang2);
			double y2 = r * sin(ang1 + dAng1);
			double z2 = r * cos(ang1 + dAng1) * sin(ang2);

			double tx1 = texR * x1 / r + texU;
			double ty1 = texR * z1 / r + texV;

			double tx2 = texR * x2 / r + texU;
			double ty2 = texR * z2 / r + texV;

			double nx = x1 / r;
			double ny = y1 / r;
			double nz = z1 / r;
			glNormal3f(nx, ny, nz);
			glTexCoord2f(tx1, ty1);
			glVertex3f(x1, y1, z1);


			nx = x2 / r;
			ny = y2 / r;
			nz = z2 / r;
			glNormal3f(nx, ny, nz);
			glTexCoord2f(tx2, ty2);
			glVertex3f(x2, y2, z2);

			ang2 += dAng2;
		}
		glEnd();
		ang1 += dAng1;
	}
}

void CGLRenderer::AddLightning() {
	glEnable(GL_LIGHTING);
	glEnable(GL_LIGHT0);
}

void CGLRenderer::DrawCone(double r, double h, double nSeg, double texU, double texV, double texR) {
	double ang, dAng;

	dAng = 2 * PI / (double)nSeg;
	ang = 0;

	glColor3f(1.0, 1.0, 1.0);
	glBegin(GL_TRIANGLE_FAN);
	glTexCoord2f(texU, texV);
	glVertex3f(0, h, 0);
	for (int i = 0; i < nSeg; i++) {

		double x = r * cos(ang);
		double y = 0;
		double z = r * sin(ang);

		double tX = texR * cos(ang) + texU;
		double tY = texR * sin(ang) + texV;

		glTexCoord2f(tX, tY);
		glVertex3f(x, y, z);

		ang += dAng;
	}
	glEnd();
}

void CGLRenderer::DrawLegSegment(double r, double h, int nSeg) {
	DrawSphere(r, 2 * nSeg, 0.25, 0.25, 0.25);
	DrawCone(r, h, nSeg, 0.75, 0.75, 0.25);
}

void  CGLRenderer::DrawLeg() {

	glEnable(GL_TEXTURE_2D);
	glBindTexture(GL_TEXTURE_2D, texSpider);
	glPushMatrix();

	DrawLegSegment(1, 10, 5);

	glTranslatef(0, 10, 0);
	glRotatef(85, 1, 0, 0);

	DrawLegSegment(1, 15, 5);

	glPopMatrix();
	glDisable(GL_TEXTURE_2D);
}

void  CGLRenderer::DrawSpiderBody() {

	glEnable(GL_TEXTURE_2D);
	glBindTexture(GL_TEXTURE_2D, texSpider);

	glPushMatrix();
	glTranslatef(0, 10, 0);

	glPushMatrix();

	glScalef(1, 0.5, 1);
	DrawSphere(2, 10, 0.75, 0.25, 0.25);

	glTranslatef(3, 0, 0);
	DrawSphere(3, 10, 0.25, 0.25, 0.25);

	glPopMatrix();

	glScalef(1, 0.8, 1);
	glTranslatef(10, 0, 0);
	DrawSphere(5, 10, 0.25, 0.25, 0.25);

	glPopMatrix();
	glDisable(GL_TEXTURE_2D);
}

void  CGLRenderer::DrawSpider() {

	glPushMatrix();
	DrawSpiderBody();

	int startRot = -45;
	int anglePom = 30;

	glTranslatef(3, 10, 0);
	glRotatef(startRot, 0, 1, 0);


	for (int i = 0; i < 4; i++) {

		glPushMatrix();

		glRotatef(i * anglePom, 0, 1, 0);
		glRotatef(45, 1, 0, 0);
		DrawLeg();

		glPopMatrix();

	}
	glPopMatrix();

	glPushMatrix();


	glTranslatef(3, 10, 0);
	glRotatef(5 * startRot, 0, 1, 0);

	for (int i = 0; i < 4; i++) {

		glPushMatrix();

		glRotatef(i * anglePom, 0, 1, 0);
		glRotatef(45, 1, 0, 0);
		DrawLeg();

		glPopMatrix();

	}

	glPopMatrix();
}