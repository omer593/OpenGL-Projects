
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include "glut.h"

const double PI = 3.14;
const int WIDTH = 600;
const int HEIGHT = 600;
double yaw = 0;
bool isDragging = false;


void DrawCylinder1(int n, double topR, double bottomR,double R,double G,double B)
{
	double alpha, teta = 2 * PI / n;

	for (alpha = 0; alpha <= 2 * PI; alpha += teta)
	{

		glBegin(GL_POLYGON);
		glColor4f(R, G, B, 1.0f);
		glVertex3d(topR * sin(alpha), 1, topR * cos(alpha));   // point 1
		glVertex3d(topR * sin(alpha + teta), 1, topR * cos(alpha + teta));   // point 2
		glVertex3d(bottomR * sin(alpha + teta), 0, bottomR * cos(alpha + teta));   // point 3
		glVertex3d(bottomR * sin(alpha), 0, bottomR * cos(alpha));   // point 4
		glEnd();

	}

}

void DrawSphere(int n, int slices,double R, double G, double B)
{
	double beta, phi = PI / slices;
	int i;

	for (beta = -PI / 2, i = 0; beta <= PI / 2; beta += phi, i++)
	{
		glPushMatrix();
		glTranslated(0, sin(beta), 0);
		glScaled(1, sin(beta + phi) - sin(beta), 1);
		DrawCylinder1(n, cos(beta + phi), cos(beta), R,  G,  B);
		glPopMatrix();
	}
}

void DrawOwl()
{
	double pupilOffset = (yaw / 2.5) * 0.05; // ממפה מ-(-2.5..2.5) ל-(-0.05..0.05)

	//wings light brown
	glPushMatrix();
	glTranslatef(0, 0, 0);
	glRotated(90, 0, 0, 1);  // סיבוב של 90 מעלות סביב ציר Z (שיעמיד את ה-Y אופקי)
	glScaled(-0.7, 1.01, -0.7);
	DrawSphere(15, 10, 0.8f, 0.5f, 0.2f);
	glPopMatrix();
	//the head
	glPushMatrix();             // שומר את המצב הנוכחי של המטריצה
	glTranslatef(0, 0, 0);      // מזיז את האובייקט
	glScaled(-0.7,1.01 ,-0.7 ); // מקטין אותו
	DrawSphere(15, 10, 0.6f, 0.3f, 0.1f);
	glPopMatrix();

	//triangle behind head
	glPushMatrix();             // שומר את המצב הנוכחי של המטריצה
	glTranslatef(0, 0, 0);      // מזיז את האובייקט
	glScaled(1, 1, 1); // מקטין אותו
	DrawCylinder1(3, 1, 0, 0.6f, 0.3f, 0.1f);
	glPopMatrix();

	//nose- light brown
	glPushMatrix();             // שומר את המצב הנוכחי של המטריצה
	glTranslatef(0, 0.2, 0);      // מזיז את האובייקט
	glScaled(-0.1, 0.2, -0.1); // מקטין אותו
	DrawSphere(15, 10, 0.8f, 0.5f, 0.2f);
	glPopMatrix();

	//left eye
	glPushMatrix();             // שומר את המצב הנוכחי של המטריצה
	glTranslatef(-0.3, 0.4, 0);      // מזיז את האובייקט
	glScaled(-0.15, 0.2, -0.15); // מקטין אותו
	DrawSphere(15, 10, 1.0f, 1.0f, 1.0f);
	glPopMatrix();
	//left pupil
	glPushMatrix();             // שומר את המצב הנוכחי של המטריצה
	glTranslatef(-0.3+ pupilOffset, 0.4, 0);      // מזיז את האובייקט
	glScaled(-0.05, 0.05, -0.05); // מקטין אותו
	DrawSphere(15, 10, 0.0f, 0.0f, 0.0f);
	glPopMatrix();

	//right eye
	glPushMatrix();             // שומר את המצב הנוכחי של המטריצה
	glTranslatef(0.3, 0.4, 0);      // מזיז את האובייקט
	glScaled(-0.15, 0.2, -0.15); // מקטין אותו
	DrawSphere(15, 10, 1.0f, 1.0f, 1.0f);
	glPopMatrix();
	//right pupil
	glPushMatrix();             // שומר את המצב הנוכחי של המטריצה
	glTranslatef(0.3+ pupilOffset, 0.4, 0);      // מזיז את האובייקט
	glScaled(-0.05, 0.05, -0.05); // מקטין אותו
	DrawSphere(15, 10, 0.0f, 0.0f, 0.0f);
	glPopMatrix();


	//line under the legs
	glPushMatrix();
	glTranslatef(0, -1, 0);
	glScaled(1.0, 0.1, 0.3);  // גובה קטן (Y), אורך שונה ב-X/Z
	DrawCylinder1(30, 1, 1, 0.0f, 0.0f, 0.0f);
	glPopMatrix();

	//left leg
	glPushMatrix();             // שומר את המצב הנוכחי של המטריצה
	glTranslatef(-0.5, -1, 0);      // מזיז את האובייקט
	glScaled(-0.08, 0.2, -0.08); // מקטין אותו
	DrawSphere(15, 10, 0.8f, 0.5f, 0.2f);
	glPopMatrix();
	glPushMatrix();             // שומר את המצב הנוכחי של המטריצה
	glTranslatef(-0.35, -1, 0);      // מזיז את האובייקט
	glScaled(-0.08, 0.2, -0.08); // מקטין אותו
	DrawSphere(15, 10, 0.8f, 0.5f, 0.2f);
	glPopMatrix();
	glPushMatrix();             // שומר את המצב הנוכחי של המטריצה
	glTranslatef(-0.2, -1, 0);      // מזיז את האובייקט
	glScaled(-0.08, 0.2, -0.08); // מקטין אותו
	DrawSphere(15, 10, 0.8f, 0.5f, 0.2f);
	glPopMatrix();

	//right leg
	glPushMatrix();             // שומר את המצב הנוכחי של המטריצה
	glTranslatef(0.5, -1, 0);      // מזיז את האובייקט
	glScaled(-0.08, 0.2, -0.08); // מקטין אותו
	DrawSphere(15, 10, 0.8f, 0.5f, 0.2f);
	glPopMatrix();
	glPushMatrix();             // שומר את המצב הנוכחי של המטריצה
	glTranslatef(0.35, -1, 0);      // מזיז את האובייקט
	glScaled(-0.08, 0.2, -0.08); // מקטין אותו
	DrawSphere(15, 10, 0.8f, 0.5f, 0.2f);
	glPopMatrix();
	glPushMatrix();             // שומר את המצב הנוכחי של המטריצה
	glTranslatef(0.2, -1, 0);      // מזיז את האובייקט
	glScaled(-0.08, 0.2, -0.08); // מקטין אותו
	DrawSphere(15, 10, 0.8f, 0.5f, 0.2f);
	glPopMatrix();
	
}

void DrawControls()
{
	// רקע
	glColor3d(0.5, 0.5, 0.5);
	glBegin(GL_POLYGON);
	glVertex2d(-5, -5);
	glVertex2d(-5, 0);
	glVertex2d(5, 0);
	glVertex2d(5, -5);
	glEnd();

	// רקע של סליידר yaw
	glColor3d(0.7, 0.7, 0.7);
	glBegin(GL_POLYGON);
	glVertex2d(-2.5, -4.5);
	glVertex2d(-2.5, -3.5);
	glVertex2d(2.5, -3.5);
	glVertex2d(2.5, -4.5);
	glEnd();

	// קו אמצעי
	glColor3d(0, 0.0, 0.4);
	glBegin(GL_LINES);
	glVertex2d(-2.5, -4.0);
	glVertex2d(2.5, -4.0);
	glEnd();

	// המלבן הצהוב
	glColor3d(1, 1, 0);
	glBegin(GL_POLYGON);
	glVertex2d(yaw - 0.2, -4.3);
	glVertex2d(yaw - 0.2, -3.7);
	glVertex2d(yaw + 0.2, -3.7);
	glVertex2d(yaw + 0.2, -4.3);
	glEnd();

	// קו עזר על המלבן
	glColor3d(0, 0.0, 0.4);
	glBegin(GL_LINES);
	glVertex2d(yaw, -4.3);
	glVertex2d(yaw, -3.7);
	glEnd();

}

void init()
{
	glClearColor(0.5f, 0.5f, 0.5f, 1.0f);// color of window background
	glOrtho(-5, 5, -5, 5, -5, 5); // set the coordinates system

}


void display()
{
	glClear(GL_COLOR_BUFFER_BIT); // clean frame buffer


	glPushMatrix();             // שומר את המצב הנוכחי של המטריצה
	glTranslatef(0, 2, 0);      // מזיז את האובייקט
	//glScaled(-0.7, -0.7, -0.7); // מקטין אותו
	DrawOwl();
	glPopMatrix();
	

	//glPushMatrix();             // שומר את המצב הנוכחי של המטריצה
	//glTranslatef(0, -3, 0);      // מזיז את האובייקט
	////glScaled(-0.7, -0.7, -0.7); // מקטין אותו
	DrawControls();
	/*glPopMatrix();*/
	
	


	glutSwapBuffers(); // show all
}
void motion(int x, int y)
{
	if (isDragging)
	{
		double xx = 10.0 * ((double)x / WIDTH) - 5.0;
		// הגבלת הערך לטווח הסליידר
		if (xx < -2.5) xx = -2.5;
		if (xx > 2.5) xx = 2.5;
		yaw = xx;
	}

}


void mouse(int button, int state, int x, int y)
{
	if (button == GLUT_LEFT_BUTTON) {
		if (state == GLUT_DOWN) {
			// המר את מיקום העכבר לקואורדינטות OpenGL
			double xx = 10.0 * ((double)x / WIDTH) - 5.0;
			double yy = 10.0 * ((double)(HEIGHT - y) / HEIGHT) - 5.0;


			double dx = fabs(xx - yaw);
			double dy = fabs(yy + 4.0); // כי הסליידר בגובה -0.45

			if (dx < 0.3 && dy < 0.5) {
				isDragging = true;
			}
		}
		else {
			isDragging = false; // אם שחררו את הכפתור
		}
	}
}

void idle() 
{
	glutPostRedisplay();
}


void main(int argc, char* argv[]) 
{
	glutInit(&argc, argv);
	glutInitDisplayMode(GLUT_RGB | GLUT_DOUBLE);
	glutInitWindowSize(600, 600);
	glutInitWindowPosition(400, 100);
	glutCreateWindow("Owl Try");

	glutDisplayFunc(display);
	glutIdleFunc(idle);
	glutMotionFunc(motion);
	glutMouseFunc(mouse);

	init();

	glutMainLoop();
}