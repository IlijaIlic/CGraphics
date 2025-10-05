#pragma once

class CGLRenderer
{
public:
	CGLRenderer(void);
	virtual ~CGLRenderer(void);

	bool CreateGLContext(CDC* pDC);			// kreira OpenGL Rendering Context
	void PrepareScene(CDC* pDC);			// inicijalizuje scenu,
	void Reshape(CDC* pDC, int w, int h);	// kod koji treba da se izvrsi svaki put kada se promeni velicina prozora ili pogleda i
	void DrawScene(CDC* pDC);				// iscrtava scenu
	void DestroyScene(CDC* pDC);			// dealocira resurse alocirane u drugim funkcijama ove klase,
	void MakeHouse(int wh, int step, bool krov);

	void SetAngles(float angle_h, float angle_v);

	void DrawAxis();

	void DrawGrid(double width, double height, int nSegW, int nSegH);

	void DrawPostolje();

	void DrawSfera(double r, int seg);

	float get_x(float r, float angle);

	float get_y(float r, float angle);

	void DrawValjak(double r, double r2, double h, int seg);

	void DrawKvadar(double w, double h, double d);

	CPoint GetAngle() { return  CPoint(angle_v, angle_h); }

	void LightSwitch();

	
	void DrawSvetlo(int x, int y, int z, int cx, int xy, int cz);

	float angle_h;
	float angle_v;
	float camZoom;
	bool lightOnOf;

protected:
	HGLRC	 m_hrc; //OpenGL Rendering Context 

};
