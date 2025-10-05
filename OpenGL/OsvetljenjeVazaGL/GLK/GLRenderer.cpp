#include "StdAfx.h"
#include "GLRenderer.h"
#include "GL\gl.h"
#include "GL\glu.h"
#include "GL\glaux.h"
#include "GL\glut.h"
//#pragma comment(lib, "GL\\glut32.lib")

CGLRenderer::CGLRenderer(void)
{
	angle_h = 0;
	angle_v = 0;
	camZoom = 1.0f;
	lightOnOf = true;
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
	glClearColor(0.2, 0.2, 0.3, 1);
	glEnable(GL_DEPTH_TEST);
	glEnable(GL_LIGHTING);

	glEnable(GL_NORMALIZE);
	glEnable(GL_COLOR_MATERIAL);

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

	glRotatef(angle_h, .0, 0, 1.0); //omogucava pomeranje misem po celoj sceni
	glRotatef(-angle_v, 0, 1.0, .0);
	glScalef(camZoom, camZoom, camZoom);
	DrawAxis();
	DrawGrid(25, 25, 10, 10);

	if (lightOnOf)
		glDisable(GL_LIGHT0);
	else
		glEnable(GL_LIGHT0);	// DIREKCIONO SVETLO

	GLfloat light0Dir[] = { -1.0f, -1.0f, -1.0f, 0.0f };
	GLfloat light0Ambient[] = { 0.2f, 0.2f, 0.2f, 1.0f };
	GLfloat light0Diffuse[] = { 0.4f, 0.4f, 0.4f, 1.0f };
	GLfloat light0Specular[] = { 0.8f, 0.5f, 0.5f, 1.0f };
	glLightfv(GL_LIGHT0, GL_POSITION, light0Dir);
	glLightfv(GL_LIGHT0, GL_AMBIENT, light0Ambient);
	glLightfv(GL_LIGHT0, GL_DIFFUSE, light0Diffuse);
	glLightfv(GL_LIGHT0, GL_SPECULAR, light0Specular);

	if (lightOnOf)
		glDisable(GL_LIGHT1);
	else
		glEnable(GL_LIGHT1);	// AMBIJENTALNO SVETLO

	GLfloat light1Dir[] = { 0.0f, -10.0f, 1.0f, 1.0f };
	GLfloat light1Ambient[] = { 0.4f, 0.4f, 0.4f, 1.0f };
	GLfloat light1Diffuse[] = { 0.5f, 0.5f, 0.5f, 1.0f };
	GLfloat light1Specular[] = { 0.7f, 0.7f, 0.7f, 1.0f };
	glLightfv(GL_LIGHT1, GL_POSITION, light1Dir);
	glLightfv(GL_LIGHT1, GL_AMBIENT, light1Ambient);
	glLightfv(GL_LIGHT1, GL_DIFFUSE, light1Diffuse);
	glLightfv(GL_LIGHT1, GL_SPECULAR, light1Specular);

	glLightf(GL_LIGHT1, GL_CONSTANT_ATTENUATION, 1.0f);   // base intensity
	glLightf(GL_LIGHT1, GL_LINEAR_ATTENUATION, 0.05f);  // dim as distance grows
	glLightf(GL_LIGHT1, GL_QUADRATIC_ATTENUATION, 0.01f);  // quadratic falloff



	if (lightOnOf)
		glDisable(GL_LIGHT2);
	else
		glEnable(GL_LIGHT2);

	// SPOTLIGHT 1
	GLfloat spotlight1_pos[] = { 0.0f, 7.0f, -12.0f, 1.0f }; // w=1 positional
	GLfloat spotlight1_dir[] = { 0.0f, 0.0f, 1.0f };     // direction vector
	GLfloat spotlight1_diffuse[] = { 10.0f, 0.0f, 0.0f, 1.0f };
	GLfloat spotlight1_specular[] = { 10.0f, 0.0f, 0.0f, 1.0f };

	glLightfv(GL_LIGHT2, GL_POSITION, spotlight1_pos);
	glLightfv(GL_LIGHT2, GL_SPOT_DIRECTION, spotlight1_dir);
	glLightf(GL_LIGHT2, GL_SPOT_CUTOFF, 10.0f);  // cone angle in degrees
	glLightf(GL_LIGHT2, GL_SPOT_EXPONENT, 20.0f); // focus of the spot
	glLightfv(GL_LIGHT2, GL_DIFFUSE, spotlight1_diffuse);
	glLightfv(GL_LIGHT2, GL_SPECULAR, spotlight1_specular);

	if (lightOnOf)
		glDisable(GL_LIGHT3);
	else
		glEnable(GL_LIGHT3);	// SPOTLIGHT 2

	GLfloat spotlight2_pos[] = { 0.0f, 15.0f, 0.0f, 1.0f }; // w=1 positional
	GLfloat spotlight2_dir[] = { 0.0f, -1.0f, 0.0f };     // direction vector
	GLfloat spotlight2_diffuse[] = { 0.0f, 0.0f, 10.0f, 1.0f };
	GLfloat spotlight2_specular[] = { 0.0f, 0.0f, 10.0f, 1.0f };

	glLightfv(GL_LIGHT3, GL_POSITION, spotlight2_pos);
	glLightfv(GL_LIGHT3, GL_SPOT_DIRECTION, spotlight2_dir);
	glLightf(GL_LIGHT3, GL_SPOT_CUTOFF, 20.0f);  // cone angle in degrees
	glLightf(GL_LIGHT3, GL_SPOT_EXPONENT, 20.0f); // focus of the spot
	glLightfv(GL_LIGHT3, GL_DIFFUSE, spotlight2_diffuse);
	glLightfv(GL_LIGHT3, GL_SPECULAR, spotlight2_specular);

	// MATERIJAL
	GLfloat mat_ambient[] = { 0.2f, 0.2f, 0.2f, 1.0f };
	GLfloat mat_diffuse[] = { 0.4f, 0.4f, 0.4f, 1.0f };
	GLfloat mat_specular[] = { 0.7f, 0.7f, 0.7f, 1.0f };  // almost no shine
	GLfloat mat_shininess[] = { 5.0f };                     // very broad/dull

	glMaterialfv(GL_FRONT, GL_AMBIENT, mat_ambient);
	glMaterialfv(GL_FRONT, GL_DIFFUSE, mat_diffuse);
	glMaterialfv(GL_FRONT, GL_SPECULAR, mat_specular);
	glMaterialfv(GL_FRONT, GL_SHININESS, mat_shininess);

	MakeHouse(30, 100, false);

	DrawPostolje();

	GLfloat mat2_ambient[] = { 1.0f, 1.0f, 1.0f, 1.0f };
	GLfloat mat2_diffuse[] = { 0.4f, 0.4f, 0.4f, 1.0f };
	GLfloat mat2_specular[] = { 0.0f, 0.0f, 0.0f, 1.0f };  // almost no shine
	GLfloat mat2_shininess[] = { 5.0f };
	glMaterialfv(GL_FRONT, GL_AMBIENT, mat2_ambient);
	glMaterialfv(GL_FRONT, GL_DIFFUSE, mat2_diffuse);
	glMaterialfv(GL_FRONT, GL_SPECULAR, mat2_specular);
	glMaterialfv(GL_FRONT, GL_SHININESS, mat2_shininess);

	glColor3f(1.0, 0.0, 1.0);
	DrawSvetlo(0, 7, 12, 4, 5, 6);

	glColor3f(1.0, 0.0, 0.0);
	DrawSvetlo(0, 7, -12, 4, 5, 6);

	glColor3f(0.0, 0.0, 1.0);
	DrawSvetlo(0, 15, 0, 4, 5, 6);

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
	gluLookAt(5.0, 5.0, 4.0, 0.0, 2, 0.0, 0.0, 1.0, 0.0);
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

void CGLRenderer::MakeHouse(int wh, int step, bool krov)
{
	glPushMatrix();


	float pom = (float)wh / step;
	glColor3f(0.6, 0.6, 0.6);

	glBegin(GL_QUADS);
	for (int i = -step / 2; i < step / 2; i++) {
		for (int j = -step / 2; j < step / 2; j++) {
			glNormal3f(0.0, 1.0, 0.0);
			glVertex3f(i * pom, 0.0f, j * pom);
			glVertex3f((i + 1) * pom, 0.0f, j * pom);
			glVertex3f((i + 1) * pom, 0.0f, (j + 1) * pom);
			glVertex3f(i * pom, 0.0f, (j + 1) * pom);
		}
	}
	glEnd();


	glBegin(GL_QUADS);
	for (int i = -step / 2; i < step / 2; i++) {
		for (int j = 0; j < step; j++) {
			glNormal3f(0.0, 0.0, -1.0);
			glVertex3f(i * pom, j * pom, wh / 2);
			glVertex3f((i + 1) * pom, j * pom, wh / 2);
			glVertex3f((i + 1) * pom, (j + 1) * pom, wh / 2);
			glVertex3f(i * pom, (j + 1) * pom, wh / 2);
		}
	}
	glEnd();


	glBegin(GL_QUADS);
	for (int i = -step / 2; i < step / 2; i++) {
		for (int j = 0; j < step; j++) {
			glNormal3f(0.0, 0.0, -1.0);
			glVertex3f(i * pom, j * pom, -wh / 2);
			glVertex3f((i + 1) * pom, j * pom, -wh / 2);
			glVertex3f((i + 1) * pom, (j + 1) * pom, -wh / 2);
			glVertex3f(i * pom, (j + 1) * pom, -wh / 2);
		}
	}
	glEnd();

	glBegin(GL_QUADS);
	for (int i = -step / 2; i < step / 2; i++) {
		for (int j = 0; j < step; j++) {
			glNormal3f(0.0, 0.0, -1.0);
			glVertex3f(-wh / 2, j * pom, i * pom);
			glVertex3f(-wh / 2, j * pom, (i + 1) * pom);
			glVertex3f(-wh / 2, (j + 1) * pom, (i + 1) * pom);
			glVertex3f(-wh / 2, (j + 1) * pom, i * pom);
		}
	}
	glEnd();

	glBegin(GL_QUADS);
	for (int i = -step / 2; i < step / 2; i++) {
		for (int j = 0; j < step - 1; j++) {
			glNormal3f(0.0, 0.0, 1.0);
			glVertex3f(wh / 2, j * pom, i * pom);
			glVertex3f(wh / 2, j * pom, (i + 1) * pom);
			glVertex3f(wh / 2, (j + 1) * pom, (i + 1) * pom);
			glVertex3f(wh / 2, (j + 1) * pom, i * pom);
		}
	}
	glEnd();


	if (krov) {

	}

	glPopMatrix();
}

void CGLRenderer::SetAngles(float h, float v)
{
	angle_h = v;
	angle_v = h;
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

void CGLRenderer::DrawGrid(double width, double height, int nSegW, int nSegH)
{
	glBegin(GL_LINES);

	glColor3f(1.0, 0.5, 0.0);
	for (float i = (double)-height / 2; i <= height / 2; i += (double)height / nSegH) {
		glVertex3f((double)-width / 2, 0.0, i);
		glVertex3f((double)width / 2, 0.0, i);
	}
	for (float i = (double)-width / 2; i <= width / 2; i += (double)width / nSegW) {
		glVertex3f(i, 0.0, (double)-height / 2);
		glVertex3f(i, 0.0, (double)height / 2);
	}

	glEnd();
}


void CGLRenderer::DrawPostolje() {

	glColor3f(0.3, 0.3, 0.3);

	//SFERA
	glPushMatrix();

	glTranslatef(0, 0.5, 0);
	DrawSfera(1, 50);

	glPopMatrix();

	//VALJAK
	glPushMatrix();

	glTranslatef(0, 2, 0);
	DrawValjak(0.5, 0.5, 2, 50);

	glPopMatrix();

	//POSTOLJE KVADAR
	glPushMatrix();

	glTranslatef(0, 3, 0);
	DrawKvadar(3, 1, 3);

	glPopMatrix();

	/* POCETAK VAZE */

	glPushMatrix();

	glColor3f(0.0, 1.0, 1.0); // PLAVA
	glTranslatef(0, 4.1, 0);
	DrawValjak(1, 0.7, 0.3, 50);

	glColor3f(1.0, 0.0, 1.0); // ROZE
	glTranslatef(0, 0.3, 0);
	DrawValjak(0.7, 0.5, 0.3, 50);

	glColor3f(0.0, 1.0, 1.0); // PLAVA
	glTranslatef(0, 0.3, 0);
	DrawValjak(0.5, 0.5, 0.3, 50);

	glColor3f(1.0, 0.0, 1.0); // ROZE
	glTranslatef(0, 0.3, 0);
	DrawValjak(0.5, 0.5, 0.3, 50);

	glColor3f(0.0, 1.0, 1.0); // PLAVA
	glTranslatef(0, 0.3, 0);
	DrawValjak(0.5, 0.7, 0.3, 50);

	glColor3f(1.0, 0.0, 1.0); // ROZE
	glTranslatef(0, 0.3, 0);
	DrawValjak(0.7, 0.5, 0.3, 50);

	glColor3f(0.0, 1.0, 1.0); // PLAVA
	glTranslatef(0, 0.3, 0);
	DrawValjak(0.5, 0.7, 0.3, 50);

	glColor3f(1.0, 0.0, 1.0); // ROZE
	glTranslatef(0, 0.3, 0);
	DrawValjak(0.7, 1, 0.3, 50);

	glColor3f(0.0, 1.0, 1.0); // PLAVA
	glTranslatef(0, 0.3, 0);
	DrawValjak(1, 0.7, 0.3, 50);

	glColor3f(1.0, 0.0, 1.0); // ROZE
	glTranslatef(0, 0.3, 0);
	DrawValjak(0.7, 0.5, 0.3, 50);

	glColor3f(0.0, 1.0, 1.0); // PLAVA
	glTranslatef(0, 0.3, 0);
	DrawValjak(0.5, 0.7, 0.3, 50);

	glColor3f(1.0, 0.0, 1.0); // ROZE
	glTranslatef(0, 0.3, 0);
	DrawValjak(0.7, 0.5, 0.3, 50);

	glColor3f(0.0, 1.0, 1.0); // PLAVA
	glTranslatef(0, 0.3, 0);
	DrawValjak(0.5, 0.7, 0.3, 50);

	glColor3f(1.0, 0.0, 1.0); // ROZE
	glTranslatef(0, 0.3, 0);
	DrawValjak(0.7, 1, 0.3, 50);




	glPopMatrix();

}


void CGLRenderer::DrawSfera(double r, int seg) {

	for (int i = 0; i < seg; i++) {

		double alfa = 3.1415926535 * (-0.5 + (double)(i) / seg);
		double z0 = sin(alfa);
		double zr0 = cos(alfa);

		double beta = 3.1415926535 * (-0.5 + (double)(i + 1) / seg);
		double z1 = sin(beta);
		double zr1 = cos(beta);

		glBegin(GL_QUAD_STRIP);
		for (int j = 0; j <= seg; j++) {

			double lng = 2 * 3.1415926535 * (double)(j) / seg;
			double x = cos(lng);
			double y = sin(lng);


			glNormal3f(x * zr0, y * zr0, z0);
			glVertex3f(r * x * zr0, r * y * zr0, r * z0);
			glNormal3f(x * zr1, y * zr1, z1);
			glVertex3f(r * x * zr1, r * y * zr1, r * z1);

		}
		glEnd();
	}
}

float CGLRenderer::get_x(float r, float angle) {
	return r * cosf(angle);
}

float CGLRenderer::get_y(float r, float angle) {
	return r * sinf(angle);
}

void CGLRenderer::DrawValjak(double r1, double r2, double h, int seg) {

	// OMOTAC
	float step = (2 * 3.14159) / seg;

	glBegin(GL_QUAD_STRIP);
	for (int i = 0; i < seg; i++) {

		float angle = i * step;
		float nx = cos(angle);
		float ny = (r1 - r2) / h;
		float nz = sin(angle);

		//NORMALIZACIJA
		float length = sqrt(nx * nx + ny * ny + nz * nz);
		nx /= length;
		ny /= length;
		nz /= length;

		glNormal3f(nx, ny, nz);
		glVertex3f(get_x(r1, i * step), -h / 2, get_y(r1, i * step));
		glVertex3f(get_x(r1, (i + 1) * step), -h / 2, get_y(r1, (i + 1) * step));
		glVertex3f(get_x(r2, i * step), h / 2, get_y(r2, i * step));
		glVertex3f(get_x(r2, (i + 1) * step), h / 2, get_y(r2, (i + 1) * step));
	}
	glEnd();
}

void CGLRenderer::DrawKvadar(double w, double h, double d) {


	glBegin(GL_QUADS);

	glNormal3f(0.0, -1.0, 0.0);
	glVertex3f(-w / 2, 0, -d / 2);
	glVertex3f(-w / 2, 0, d / 2);
	glVertex3f(w / 2, 0, d / 2);
	glVertex3f(w / 2, 0, -d / 2);

	glEnd();

	glBegin(GL_QUADS);


	glNormal3f(-1.0, 0.0, 0.0);
	glVertex3f(-w / 2, 0, -d / 2);
	glVertex3f(-w / 2, 0, d / 2);
	glVertex3f(-w / 2, h, d / 2);
	glVertex3f(-w / 2, h, -d / 2);

	glEnd();

	glBegin(GL_QUADS);

	glNormal3f(1.0, 0.0, 0.0);
	glVertex3f(w / 2, 0, -d / 2);
	glVertex3f(w / 2, 0, d / 2);
	glVertex3f(w / 2, h, d / 2);
	glVertex3f(w / 2, h, -d / 2);

	glEnd();

	glBegin(GL_QUADS);

	glNormal3f(0.0, 0.0, -1.0);
	glVertex3f(-w / 2, 0, d / 2);
	glVertex3f(w / 2, 0, d / 2);
	glVertex3f(w / 2, h, d / 2);
	glVertex3f(-w / 2, h, d / 2);

	glEnd();

	glBegin(GL_QUADS);

	glNormal3f(0.0, 0.0, 1.0);
	glVertex3f(-w / 2, 0, -d / 2);
	glVertex3f(w / 2, 0, -d / 2);
	glVertex3f(w / 2, h, -d / 2);
	glVertex3f(-w / 2, h, -d / 2);

	glEnd();

	glBegin(GL_QUADS);
	glNormal3f(0.0, 1.0, 0.0);
	glVertex3f(-w / 2, h, -d / 2);
	glVertex3f(-w / 2, h, d / 2);
	glVertex3f(w / 2, h, d / 2);
	glVertex3f(w / 2, h, -d / 2);

	glEnd();
}

void CGLRenderer::LightSwitch()
{
	lightOnOf = !lightOnOf;
}

void CGLRenderer::DrawSvetlo(int x, int y, int z, int cx, int xy, int cz)
{
	glPushMatrix();
	glTranslatef(x, y, z);
	DrawSfera(0.2, 50);
	glPopMatrix();
}
