#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include "glut.h"


const double PI = 3.14;
double tresmove = 0;
double keymove = 0;
const int GSZ = 150;
const int W = 600;
const int H = 600;
bool isDraggingleft = false;
bool isDraggingright = false;
double R = 1.0, G = 0.0, B = 0.0;



double ground[GSZ][GSZ] = { 0 };

double eyex = 0, eyey = 20, eyez = 20;
double dx = 0, dy = 0, dz = 0;
double speed = 0;
double angular_speed = 0;
double sight_angle = PI;
double dir[3] = { sin(sight_angle),0,cos(sight_angle) };  // dir (x,y,z)
double offset = 0;
bool build_ground = false;

const int TW = 512;
const int TH = 512;
unsigned char tx0[TH][TW][3];//floor
unsigned char tx1[TH][TW][3];//wood
unsigned char* bmp;

void ReadPicture( char* fname)
{
	int size;
	FILE* pf = fopen(fname, "rb");
	BITMAPFILEHEADER bf;
	BITMAPINFOHEADER bi;

	fread(&bf, sizeof(bf), 1, pf);
	fread(&bi, sizeof(bi), 1, pf);

	size = bi.biHeight * bi.biWidth * 3;

	bmp = (unsigned char*)malloc(size);

	fread(bmp, 1, size, pf);

	fclose(pf);
}

void setTexture(int num_texture)
{
	int i, j, k = 0;

	for (i = 0; i < TH; i++)
	{
		for (j = 0; j < TW; j++)
		{
			switch (num_texture)
			{
			case 0: // floor
				tx0[i][j][0] = bmp[k + 2]; // red
				tx0[i][j][1] = bmp[k + 1]; // green
				tx0[i][j][2] = bmp[k];     // blue
				break;

			case 1: // wood
				tx1[i][j][0] = bmp[k + 2]; // red
				tx1[i][j][1] = bmp[k + 1]; // green
				tx1[i][j][2] = bmp[k];     // blue
				break;
			}
			k += 3;
		}
	}
}



void DrawCylinder1(int n, double topR, double bottomR)
{
	double alpha, teta =  PI / n;
	glEnable(GL_TEXTURE_2D);
	glBindTexture(GL_TEXTURE_2D, 1);
	glTexEnvf(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_REPLACE);
	for (alpha = 0; alpha <=  PI; alpha += teta)
	{

		glBegin(GL_POLYGON);
		glTexCoord2d(0, 0);	glVertex3d(topR * sin(alpha), 1, topR * cos(alpha));   // point 1
		glTexCoord2d(3, 0);glVertex3d(topR * sin(alpha + teta), 1, topR * cos(alpha + teta));   // point 2
		glTexCoord2d(3, 3);	glVertex3d(bottomR * sin(alpha + teta), 0, bottomR * cos(alpha + teta));   // point 3
		glTexCoord2d(0, 3);	glVertex3d(bottomR * sin(alpha), 0, bottomR * cos(alpha));   // point 4
		glEnd();

	}
	glDisable(GL_TEXTURE_2D);

}
void DrawHalfCircle(float radius, int segments) {
	float angleStep =  PI / segments;

	glBegin(GL_POLYGON);
	for (int i = 0; i < segments; ++i) {
		float angle = i * angleStep;
		float x = radius * cos(angle);
		float y = radius * sin(angle);
		glVertex2f(x, y);  // ציור בנקודות במישור XY
	}
	glEnd();
}
void DrawCircle(float radius, int segments) {
	float angleStep = 2*PI / segments;

	glBegin(GL_LINE_LOOP);
	for (int i = 0; i < segments; ++i) {
		float angle = i * angleStep;
		float x = radius * cos(angle);
		float y = radius * sin(angle);
		glVertex2f(x, y);  // ציור בנקודות במישור XY
	}
	glEnd();
}

void DrawColorCube()
{

	// bottom
	glBegin(GL_POLYGON);
	glColor3d(1, 0, 1); // magenta
	glVertex3d(1, -1, 1);
	glColor3d(0, 0, 0); // black
	glVertex3d(1, -1, -1);
	glColor3d(0, 1, 1); // cyan
	glVertex3d(-1, -1, -1);
	glColor3d(0, 0, 1); // blue
	glVertex3d(-1, -1, 1);
	glEnd();

	// left
	glBegin(GL_POLYGON);
	glColor3d(1, 1, 1); // white
	glVertex3d(-1, 1, 1);
	glColor3d(0, 1, 0); // green
	glVertex3d(-1, 1, -1);
	glColor3d(0, 1, 1); // cyan
	glVertex3d(-1, -1, -1);
	glColor3d(0, 0, 1); // blue
	glVertex3d(-1, -1, 1);
	glEnd();
	// rear
	glEnable(GL_TEXTURE_2D);
	glBindTexture(GL_TEXTURE_2D, 1);
	glTexEnvf(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_REPLACE);
	glBegin(GL_POLYGON);
	glTexCoord2d(0, 0);
	glVertex3d(1, 1, -1);
	glTexCoord2d(1, 0);
	glVertex3d(-1, 1, -1);
	glTexCoord2d(1, 1);
	glVertex3d(-1, -1, -1);
	glTexCoord2d(0, 1);
	glVertex3d(1, -1, -1);
	glEnd();
	glDisable(GL_TEXTURE_2D);
	// right
	glBegin(GL_POLYGON);
	glColor3d(1, 0, 0); // red
	glVertex3d(1, 1, 1);
	glColor3d(1, 1, 0); // yellow
	glVertex3d(1, 1, -1);
	glColor3d(0, 0, 0); // black
	glVertex3d(1, -1, -1);
	glColor3d(1, 0, 1); // magenta
	glVertex3d(1, -1, 1);
	glEnd();

	// front
	glEnable(GL_TEXTURE_2D);
	glBindTexture(GL_TEXTURE_2D, 1);
	glTexEnvf(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_REPLACE);

	glBegin(GL_POLYGON);
	glTexCoord2d(0, 0);glVertex3d(1, 1, 1);
	glTexCoord2d(1, 0);glVertex3d(-1, 1, 1);
	glTexCoord2d(1, 1);glVertex3d(-1, -1, 1);
	glTexCoord2d(0, 1);glVertex3d(1, -1, 1);
	glEnd();

	glDisable(GL_TEXTURE_2D);
}

void cover()
{
	glPushMatrix();
	glTranslatef(0, 2, 0);
	glRotatef(90, 1, 0, 0);      // מסובב כך שהגליל עובר מציר Y לציר Z
	glRotatef(90 , 0, 1, 0);      // מוסיף סיבוב נוסף סביב Y כך שיווצר חצי עיגול אופקי
	glScaled(1, 3, 1);
	DrawCylinder1(35, 1, 1);     // חצי גליל
	glPopMatrix();

	//left
	glPushMatrix();             // שומר את המצב הנוכחי של המטריצה
	glTranslatef(0, 2, 3);      // מזיז את האובייקט
	/*glScaled(1, 3, 1);*/
	DrawHalfCircle(1, 17.5);
	glPopMatrix();

	//right
	glPushMatrix();             // שומר את המצב הנוכחי של המטריצה
	glTranslatef(0, 2, 0);      // מזיז את האובייקט
	/*glScaled(1, 3, 1);*/
	DrawHalfCircle(1, 17.5);
	glPopMatrix();

}
void key()
{
	glPushMatrix();
	// קו הגוף של המפתח
	glBegin(GL_LINE_LOOP);
	glColor3d(0, 0, 0); // black
	glVertex3d(0, 0.2, -0.5);
	glVertex3d(0, 0.2, 0.5);
	glEnd();

	// הראש של המפתח באמצע, על אותו מרכז
	glPushMatrix();
	glTranslatef(0, 0.2, -0.5);     // שים את העיגול בקצה
	glRotatef(90, 0, 1, 0);         // עיגול פונה קדימה
	DrawCircle(0.2, 30);
	glPopMatrix();

	glPopMatrix();
}

void Tresure()
{

	glPushMatrix();

	// תזוזה לציר הסיבוב (אחורי המכסה)
	glTranslatef(0, 3.5, 0);                // בגובה המכסה, אחורה - z = 0
	glRotatef(-tresmove * 90, 0, 0, 1);   // פתיחה סביב ציר X
	glTranslatef(0, -2.5, 0);               // מחזיר למקומו המקורי

	cover();

	glPopMatrix();


	glPushMatrix();             // שומר את המצב הנוכחי של המטריצה
	glTranslatef(0, 2, 1.5);      // מזיז את האובייקט
	glScaled(1, 1,1.5);
	DrawColorCube();
	glPopMatrix();


	glPushMatrix();
	glTranslatef(-0.8, 2.5, 1.5);     // מיקום המפתח
	glTranslatef(0, 0, -0.1);         // מעביר את ציר הסיבוב למרכז המפתח
	glRotatef(90, 0, 1, 0);
	glRotatef(keymove * 180, 0, 0, 1); // סיבוב
	glTranslatef(0, 0, 0.1);          // מחזיר חזרה
	key();
	glPopMatrix();

	
	
}
void SetColor(double h)
{
	h = fabs(h);

	// sand
	if (h < 0.3)
		glColor3d(0.9, 0.9, 0.65);
	// grass
	else if (h < 2.8)
		glColor3d(0.3 + h / 10, 0.8 - h / 5, 0);
	// stones
	else if (h < 5)
		glColor3d(0.2 + h / 12, 0.2 + h / 12, 0.2 + h / 14);
	else	// snow

		glColor3d(h / 10, h / 10, h / 8);

}

void DrawFlatGround(double height = 0.0)
{
	double brownR = 0.6;
	double brownG = 0.4;
	double brownB = 0.2;
	glEnable(GL_TEXTURE_2D);
	glBindTexture(GL_TEXTURE_2D, 0);
	glTexEnvf(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_REPLACE);

	for (int i = 1; i < GSZ; i++) {
		for (int j = 1; j < GSZ; j++) {
			// במקום לקרוא ל-ground[i][j] - פשוט נשתמש ב-height
			glBegin(GL_POLYGON);
			glColor3d(brownR, brownG, brownB);
			glTexCoord2d(0, 0);	glVertex3d(j - GSZ / 2, height, i - GSZ / 2);
			glTexCoord2d(1, 0);	glVertex3d(j - GSZ / 2, height, i - 1 - GSZ / 2);
			glTexCoord2d(1, 1);	glVertex3d(j - 1 - GSZ / 2, height, i - 1 - GSZ / 2);
			glTexCoord2d(0, 1);	glVertex3d(j - 1 - GSZ / 2, height, i - GSZ / 2);
			glEnd();
		}
	}
	glDisable(GL_TEXTURE_2D);
}

void DrawControls()
{
	glColor3d(0.5, 0.5, 0.5);

	glBegin(GL_POLYGON);
	glVertex2d(-1, -1);
	glVertex2d(-1, 1);
	glVertex2d(1, 1);
	glVertex2d(1, -1);
	glEnd();

	// left control - HORIZONTAL (שמאלי)
	glColor3d(0.6, 0.6, 0.4); // גוון אפור-חום
	glBegin(GL_POLYGON);
	glVertex2d(-0.95, -0.1);
	glVertex2d(-0.5, -0.1);
	glVertex2d(-0.5, -0.4);
	glVertex2d(-0.95, -0.4);
	glEnd();
	glColor3d(0, 0.0, 0.4);
	glBegin(GL_LINES);
	glVertex2d(-0.95, -0.25);
	glVertex2d(-0.5, -0.25);
	glEnd();
	glColor3d(1, 1, 0);
	// ממיר את keymove מטווח [-0.9, 0.9] לטווח [-0.95, -0.5]
	double leftSliderPos = -0.95 + (keymove + 0.9) * 0.45 / 1.8;
	glBegin(GL_POLYGON);
	glVertex2d(leftSliderPos - 0.03, -0.28);
	glVertex2d(leftSliderPos + 0.03, -0.28);
	glVertex2d(leftSliderPos + 0.03, -0.22);
	glVertex2d(leftSliderPos - 0.03, -0.22);
	glEnd();
	// קווים אנכיים על הידית
	glColor3d(0, 0.0, 0.4);
	for (double i = -0.02; i <= 0.02; i += 0.01) {
		glBegin(GL_LINES);
		glVertex2d(leftSliderPos + i, -0.28);
		glVertex2d(leftSliderPos + i, -0.22);
		glEnd();
	}

	// right control - HORIZONTAL (ימני)
	glColor3d(0.6, 0.6, 0.4); // גוון אפור-חום
	glBegin(GL_POLYGON);
	glVertex2d(0.5, -0.1);
	glVertex2d(0.95, -0.1);
	glVertex2d(0.95, -0.4);
	glVertex2d(0.5, -0.4);
	glEnd();

	//RED OR GREEN
	if (keymove > 0.3)
		glColor3d(0.0, 1.0, 0.0);  // green
	else
		glColor3d(1.0, 0.0, 0.0);  // red

	glBegin(GL_POLYGON);
	glVertex2d(0.55, -0.05);
	glVertex2d(0.65, -0.05);
	glVertex2d(0.65, 0.05);
	glVertex2d(0.55, 0.05);
	glEnd();

	glColor3d(0, 0.0, 0.4);
	glBegin(GL_LINES);
	glVertex2d(0.5, -0.25);
	glVertex2d(0.95, -0.25);
	glEnd();
	glColor3d(1, 1, 0);
	// ממיר את tresmove מטווח [-0.9, 0.9] לטווח [0.5, 0.95]
	double rightSliderPos = 0.5 + (tresmove + 0.9) * 0.45 / 1.8;
	glBegin(GL_POLYGON);
	glVertex2d(rightSliderPos - 0.03, -0.28);
	glVertex2d(rightSliderPos + 0.03, -0.28);
	glVertex2d(rightSliderPos + 0.03, -0.22);
	glVertex2d(rightSliderPos - 0.03, -0.22);
	glEnd();
	// קווים אנכיים על הידית
	glColor3d(0, 0.0, 0.4);
	for (double i = -0.02; i <= 0.02; i += 0.01) {
		glBegin(GL_LINES);
		glVertex2d(rightSliderPos + i, -0.28);
		glVertex2d(rightSliderPos + i, -0.22);
		glEnd();
	}
}
void SpecialKeys(int key, int x, int y)
{
	switch (key)
	{
	case GLUT_KEY_LEFT:
		angular_speed += 0.001;
		break;
	case GLUT_KEY_RIGHT:
		angular_speed -= 0.001;
		break;
	case GLUT_KEY_UP:
		speed += 0.01;
		break;
	case GLUT_KEY_DOWN:
		speed -= 0.01;
		break;
	case GLUT_KEY_PAGE_UP:
		dy += 0.01;
		break;
	case GLUT_KEY_PAGE_DOWN:
		dy -= 0.01;
		break;
	}
}

void init()
{
	char name[20] = "floor.bmp";
	char name1[20] = "wood.bmp";
	glClearColor(0.53, 0.81, 0.92,0);// color of window background
	glEnable(GL_DEPTH_TEST); // test of near/far surface

	srand(time(0));

	ReadPicture(name);
	setTexture(0); // floor
	glBindTexture(GL_TEXTURE_2D, 0); // 0 is the "name" of a texture
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, TW, TH, 0, GL_RGB, GL_UNSIGNED_BYTE, tx0);

	ReadPicture(name1);
	setTexture(1); // wood
	glBindTexture(GL_TEXTURE_2D, 1); // 1 is the "name" of a texture
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, TW, TH, 0, GL_RGB, GL_UNSIGNED_BYTE, tx1);
}


void display()
{
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT); // clean frame buffer
	glViewport(0, 0, W, H);
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();

	glFrustum(-1, 1, -1, 1, 0.8, 300);

	gluLookAt(eyex, eyey, eyez,   // eye coordinates
		eyex + dir[0], eyey + dir[1], eyez + dir[2],  // Center point (POI)
		0, 1, 0);


	glMatrixMode(GL_MODELVIEW); // set focus on transformations matrix
	glLoadIdentity();
	DrawFlatGround();


	glPushMatrix();             // שומר את המצב הנוכחי של המטריצה
	glTranslatef(0,4, 0);      // מזיז את האובייקט
	glRotatef(90, 0, 1, 0);
	glScaled(2, 2, 2); // מקטין אותו
	Tresure();
	glPopMatrix();


	glViewport(0, 0, W, 100);
	glDisable(GL_DEPTH_TEST);
	glMatrixMode(GL_PROJECTION); // camera transformations
	glLoadIdentity();
	glOrtho(-1, 1, -1, 1, -1, 1);
	glMatrixMode(GL_MODELVIEW); // model transformations
	glLoadIdentity();

	DrawControls();

	glEnable(GL_DEPTH_TEST);
	
	glutSwapBuffers(); // show all
}

void idle() 
{
		

		// locomotion or ego-motion
		sight_angle += angular_speed;
		// update direction
		dir[0] = sin(sight_angle); // x
		dir[1] = 0;  // y
		dir[2] = cos(sight_angle);  //z

		eyex += speed * dir[0];
		eyey += dy;
		eyez += speed * dir[2];
		glutPostRedisplay(); // indirect call to display
	
}

void motion(int x, int y)
{
	double xx = 2.0 * ((double)x / W) - 1.0;

	if (isDraggingleft)
	{
		// ממיר מטווח [-0.95, -0.5] לטווח [-0.9, 0.9]
		if (xx < -0.95) xx = -0.95;
		if (xx > -0.5) xx = -0.5;
		keymove = (xx + 0.95) * 1.8 / 0.45 - 0.9;
	}
	else if (isDraggingright)
	{
		// ממיר מטווח [0.5, 0.95] לטווח [-0.9, 0.9]
		if (xx < 0.5) xx = 0.5;
		if (xx > 0.95) xx = 0.95;
		tresmove = (xx - 0.5) * 1.8 / 0.45 - 0.9;
	}
	glutPostRedisplay();
}


void mouse(int button, int state, int x, int y)
{
	if (button == GLUT_LEFT_BUTTON) {
		double yy = 2.0 * ((double)(H - y) / 100.0) - 1.0;
		double xx = 2.0 * ((double)x / W) - 1.0;

		if (state == GLUT_DOWN) {

			// סליידר שמאלי
			if (xx >= -0.95 && xx <= -0.5 && yy >= -0.4 && yy <= -0.1)
				isDraggingleft = true;

			// סליידר ימני
			if (xx >= 0.5 && xx <= 0.95 && yy >= -0.4 && yy <= -0.1)
				isDraggingright = true;
		}
		else {
			isDraggingleft = false;
			isDraggingright = false;
		}
	}
}


void main(int argc, char* argv[]) 
{
	glutInit(&argc, argv);
	glutInitDisplayMode(GLUT_RGB | GLUT_DOUBLE);
	glutInitWindowSize(600, 600);
	glutInitWindowPosition(400, 100);
	glutCreateWindow("tiivat otzar");

	glutSpecialFunc(SpecialKeys);
	glutDisplayFunc(display);
	glutIdleFunc(idle);
	glutMotionFunc(motion);
	glutMouseFunc(mouse);

	init();

	glutMainLoop();
}