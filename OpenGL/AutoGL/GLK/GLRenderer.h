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
	CPoint GetAngle() { return  CPoint(angle_v, angle_h); }
	float angle_h;
	float angle_v;
	float camZoom;
	void SetAngles(float angle_h, float angle_v);
	void DrawGround(int wh);
	UINT LoadTexture(char* fileName);
	void DrawKamion();
	void DrawStranica();

	void DrawAxis();

	void DrawSferu(double r, int segmentX, int segmentY);

protected:
	HGLRC	 m_hrc; //OpenGL Rendering Context 

};
