#include <stdlib.h>
#include <time.h>
#include <math.h>
#include "glut.h"

const double PI = 3.14;

double eyex = 2, eyey = 11, eyez = 20;
double dx = 0, dy = 0, dz = 0;
double speed = 0;
double angular_speed = 0;
double sight_angle = PI;
double dir[3] = { sin(sight_angle), 0, cos(sight_angle) };

double rightmove = 0;
double leftmove = 0;
bool isDraggingleft = false;
bool isDraggingright = false;
const int W = 600;
const int H = 600;

void init()
{
	glClearColor(0.4, 0.4, 0.45, 0);  // רקע אפור
	glEnable(GL_DEPTH_TEST);
	glEnable(GL_LIGHTING);
	glEnable(GL_NORMALIZE);
	glShadeModel(GL_SMOOTH);  // גרדיאנט חלק

	// מקור אור ראשי - חזק מלמעלה
	glEnable(GL_LIGHT0);
	GLfloat light0_pos[] = { 3.0, 20.0, 15.0, 1.0 };
	GLfloat light0_ambient[] = { 0.3, 0.3, 0.35, 1.0 };
	GLfloat light0_diffuse[] = { 1.0, 1.0, 1.0, 1.0 };
	GLfloat light0_specular[] = { 1.0, 1.0, 1.0, 1.0 };

	glLightfv(GL_LIGHT0, GL_POSITION, light0_pos);
	glLightfv(GL_LIGHT0, GL_AMBIENT, light0_ambient);
	glLightfv(GL_LIGHT0, GL_DIFFUSE, light0_diffuse);
	glLightfv(GL_LIGHT0, GL_SPECULAR, light0_specular);

	// מקור אור משני - מהצד
	glEnable(GL_LIGHT1);
	GLfloat light1_pos[] = { -15.0, 10.0, 8.0, 1.0 };
	GLfloat light1_ambient[] = { 0.0, 0.0, 0.0, 1.0 };
	GLfloat light1_diffuse[] = { 0.5, 0.6, 0.5, 1.0 };
	GLfloat light1_specular[] = { 0.8, 0.9, 0.8, 1.0 };

	glLightfv(GL_LIGHT1, GL_POSITION, light1_pos);
	glLightfv(GL_LIGHT1, GL_AMBIENT, light1_ambient);
	glLightfv(GL_LIGHT1, GL_DIFFUSE, light1_diffuse);
	glLightfv(GL_LIGHT1, GL_SPECULAR, light1_specular);
}

void SetMetalMaterial()
{
	// חומר מתכת ירקרק
	GLfloat mat_ambient[] = { 0.1, 0.2, 0.15, 1.0 };
	GLfloat mat_diffuse[] = { 0.3, 0.6, 0.4, 1.0 };
	GLfloat mat_specular[] = { 0.95, 1.0, 0.95, 1.0 };
	GLfloat mat_shininess[] = { 100.0 };

	glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, mat_ambient);
	glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, mat_diffuse);
	glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, mat_specular);
	glMaterialfv(GL_FRONT_AND_BACK, GL_SHININESS, mat_shininess);
}

void DrawCylinder1(int n, double topR, double bottomR)
{
	double alpha, teta = 2 * PI / n;

	for (alpha = 0; alpha <= 2 * PI; alpha += teta)
	{
		glBegin(GL_POLYGON);

		// חשב נורמלים לכל קדקוד
		double nx1 = sin(alpha);
		double nz1 = cos(alpha);
		double nx2 = sin(alpha + teta);
		double nz2 = cos(alpha + teta);

		glNormal3d(nx1, 0, nz1);
		glVertex3d(topR * sin(alpha), 1, topR * cos(alpha));

		glNormal3d(nx2, 0, nz2);
		glVertex3d(topR * sin(alpha + teta), 1, topR * cos(alpha + teta));
		glVertex3d(bottomR * sin(alpha + teta), 0, bottomR * cos(alpha + teta));

		glNormal3d(nx1, 0, nz1);
		glVertex3d(bottomR * sin(alpha), 0, bottomR * cos(alpha));

		glEnd();
	}
}

void DrawHalfSphere(int n, int slices)
{
	double beta, phi = PI / slices;
	int i;

	for (beta = 0, i = 0; beta <= PI / 2; beta += phi, i++)
	{
		glPushMatrix();
		glTranslated(0, sin(beta), 0);
		glScaled(1, sin(beta + phi) - sin(beta), 1);
		DrawCylinder1(n, cos(beta + phi), cos(beta));
		glPopMatrix();
	}
}

void DrawCircleCap(int n, double radius, double y)
{
	double alpha, teta = 2 * PI / n;

	glBegin(GL_TRIANGLE_FAN);
	glNormal3d(0, y > 0 ? 1 : -1, 0);
	glVertex3d(0, y, 0);

	for (alpha = 0; alpha <= 2 * PI; alpha += teta)
		glVertex3d(radius * sin(alpha), y, radius * cos(alpha));

	glEnd();
}

void DrawSphere(int n, int slices)
{
	double beta, phi = PI / slices;
	int i;

	for (beta = -PI / 2, i = 0; beta <= PI / 2; beta += phi, i++)
	{
		glPushMatrix();
		glTranslated(0, sin(beta), 0);
		glScaled(1, sin(beta + phi) - sin(beta), 1);
		DrawCylinder1(n, cos(beta + phi), cos(beta));
		glPopMatrix();
	}
}

void Leg()
{
	glPushMatrix();
	glTranslatef(0, 0, 0);
	glScaled(1, 1, 2);
	DrawHalfSphere(10, 15);
	DrawCircleCap(10, 1, 0);
	glPopMatrix();

	// down leg
	glPushMatrix();
	glTranslatef(0, 0, 0);
	glScaled(1, 3, 1);
	DrawCylinder1(5, 0.6, 0.6);
	glPopMatrix();

	// knee
	glPushMatrix();
	glTranslatef(0, 3, 0);
	glScaled(0.7, 0.7, 0.7);
	DrawSphere(20, 15);
	glPopMatrix();

	// upper leg
	glPushMatrix();
	glTranslatef(0, 3.2, 0);
	glScaled(1, 2.3, 1);
	DrawCylinder1(5, 0.6, 0.6);
	glPopMatrix();

	// upper knee
	glPushMatrix();
	glTranslatef(0, 5, 0);
	glScaled(0.7, 0.7, 0.7);
	DrawSphere(20, 15);
	glPopMatrix();
}

void head()
{
	// head
	glPushMatrix();
	glTranslatef(1.4, 10.5, 0.7);
	glScaled(1, 1, 1);
	DrawSphere(20, 15);
	glPopMatrix();

	// eyes
	glPushMatrix();
	glTranslatef(1.8, 10.2, 3);
	glScaled(0.1, 0.1, 0.1);

	// עיניים שחורות
	GLfloat black_ambient[] = { 0.0, 0.0, 0.0, 1.0 };
	GLfloat black_diffuse[] = { 0.1, 0.1, 0.1, 1.0 };
	GLfloat black_specular[] = { 0.3, 0.3, 0.3, 1.0 };
	GLfloat black_shininess[] = { 20.0 };

	glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, black_ambient);
	glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, black_diffuse);
	glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, black_specular);
	glMaterialfv(GL_FRONT_AND_BACK, GL_SHININESS, black_shininess);

	DrawSphere(20, 15);
	glPopMatrix();

	glPushMatrix();
	glTranslatef(1.2, 10.2, 3);
	glScaled(0.1, 0.1, 0.1);
	DrawSphere(20, 15);
	glPopMatrix();

	// החזר את החומר המתכתי
	SetMetalMaterial();

	// ears - right
	glPushMatrix();
	glTranslatef(2.5, 10.2, 1);
	glScaled(0.3, 0.3, 0.3);
	DrawSphere(20, 15);
	glPopMatrix();

	// left
	glPushMatrix();
	glTranslatef(0.5, 10.2, 1);
	glScaled(0.3, 0.3, 0.3);
	DrawSphere(20, 15);
	glPopMatrix();
}

void UpperArm()
{
	glPushMatrix();
	glTranslatef(-3.5, 0, 0);
	glRotatef(90, 0, 0, 1);
	glScaled(1, 2.3, 1);
	DrawCylinder1(5, 0.6, 0.6);
	glPopMatrix();

	// hand joint
	glPushMatrix();
	glTranslatef(-6, 0, 0);
	glScaled(0.7, 0.7, 0.7);
	DrawSphere(20, 15);
	glPopMatrix();

	// Fingers
	double y_offsets[] = { 0.4, 0.0, -0.4 };
	for (int i = 0; i < 3; i++)
	{
		glPushMatrix();
		glTranslatef(-6.7, y_offsets[i], 0);
		glRotatef(90, 0, 0, 1);
		glScaled(0.2, 2, 0.7);
		DrawSphere(20, 15);
		glPopMatrix();
	}
}
void lefthand()
{
	// Lower arm
	glPushMatrix();
	glTranslatef(0, 0, 0);
	glRotatef(90, 0, 0, 1);
	glScaled(1, 3, 1);
	DrawCylinder1(5, 0.6, 0.6);
	glPopMatrix();

	// Elbow
	glPushMatrix();
	glTranslatef(-3, 0, 0);
	glScaled(0.7, 0.7, 0.7);
	DrawSphere(20, 15);
	glPopMatrix();


	glPushMatrix();
	glTranslatef(-3, 0, 0);
	glRotated(-90 * leftmove, 0,0, 1);
	glTranslatef(3, 0, 0);
	UpperArm();
	glPopMatrix();
}

void righthand()
{
	// Lower arm
	glPushMatrix();
	glTranslatef(0, 0, 0);
	glRotatef(90, 0, 0, 1);
	glScaled(1, 3, 1);
	DrawCylinder1(5, 0.6, 0.6);
	glPopMatrix();

	// Elbow
	glPushMatrix();
	glTranslatef(-3, 0, 0);
	glScaled(0.7, 0.7, 0.7);
	DrawSphere(20, 15);
	glPopMatrix();



	glPushMatrix();
	glTranslatef(-3, 0, 0);
	glRotated(90 * rightmove, 0, 0, 1);
	glTranslatef(3, 0, 0);
	UpperArm();
	glPopMatrix();
}



void Body()
{
	Leg();

	glPushMatrix();
	glTranslatef(2.5, 0, 0);
	Leg();
	glPopMatrix();

	// upper body
	glPushMatrix();
	glTranslatef(1.25, 5.5, 0);
	glScaled(3, 3, 3);
	DrawCylinder1(30, 0.8, 0.5);
	glPopMatrix();

	glPushMatrix();
	glTranslatef(1.25, 8.1, 0);
	glScaled(2.6, 1.2, 2.2);
	DrawSphere(20, 15);
	glPopMatrix();

	// shoulders - left
	glPushMatrix();
	glTranslatef(-0.5, 8.4, 0.7);
	glScaled(0.8, 0.8, 0.8);
	DrawSphere(20, 15);
	glPopMatrix();

	// right
	glPushMatrix();
	glTranslatef(3.2, 8.4, 0.7);
	glScaled(0.8, 0.8, 0.8);
	DrawSphere(20, 15);
	glPopMatrix();

	// neck
	glPushMatrix();
	glTranslatef(1.4, 8.5, 0.8);
	DrawCylinder1(5, 0.6, 0.6);
	glPopMatrix();

	head();

	// left hand
	glPushMatrix();
	glTranslatef(-0.5, 8.5, 0);
	glRotated(-90*leftmove,0, 0,1);
	lefthand();
	glPopMatrix();

	// right hand
	glPushMatrix();
	glTranslatef(3.2, 8.5, 0);
	glRotated(-90 * rightmove, 0, 0, 1);
	glScalef(-1, 1, 1);
	righthand();
	glPopMatrix();
}

void DrawGround()
{
	int i;

	// חומר לקרקע - לבן מט
	GLfloat ground_ambient[] = { 0.8, 0.8, 0.8, 1.0 };
	GLfloat ground_diffuse[] = { 0.9, 0.9, 0.9, 1.0 };
	GLfloat ground_specular[] = { 0.1, 0.1, 0.1, 1.0 };
	GLfloat ground_shininess[] = { 5.0 };

	glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, ground_ambient);
	glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, ground_diffuse);
	glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, ground_specular);
	glMaterialfv(GL_FRONT_AND_BACK, GL_SHININESS, ground_shininess);

	// lines parallel to X
	for (i = -10; i <= 10; i++)
	{
		glBegin(GL_LINES);
		glNormal3d(0, 1, 0);
		glVertex3d(-10, 0, i);
		glVertex3d(10, 0, i);
		glEnd();
	}

	// lines parallel to Z
	for (i = -10; i <= 10; i++)
	{
		glBegin(GL_LINES);
		glNormal3d(0, 1, 0);
		glVertex3d(i, 0, -10);
		glVertex3d(i, 0, 10);
		glEnd();
	}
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

	// left control
	glColor3d(0.7, 0.7, 0.7);
	glBegin(GL_POLYGON);
	glVertex2d(-0.9, -0.9);
	glVertex2d(-0.9, 0.9);
	glVertex2d(-0.6, 0.9);
	glVertex2d(-0.6, -0.9);
	glEnd();
	glColor3d(0, 0.0, 0.4);
	glBegin(GL_LINES);
	glVertex2d(-0.75, -0.9);
	glVertex2d(-0.75, 0.9);
	glEnd();
	glColor3d(1, 1, 0);
	glBegin(GL_POLYGON);
	glVertex2d(-0.77, leftmove - 0.1);
	glVertex2d(-0.77, leftmove + 0.1);
	glVertex2d(-0.73, leftmove + 0.1);
	glVertex2d(-0.73, leftmove - 0.1);
	glEnd();

	glColor3d(0, 0.0, 0.4);
	glBegin(GL_LINES);
	glVertex2d(-0.77, leftmove);
	glVertex2d(-0.73, leftmove);
	glEnd();
	// right control
	glColor3d(0.7, 0.7, 0.7);
	glBegin(GL_POLYGON);
	glVertex2d(0.9, -0.9);
	glVertex2d(0.9, 0.9);
	glVertex2d(0.6, 0.9);
	glVertex2d(0.6, -0.9);
	glEnd();
	
	/*glColor3d(R, G, B);*/
	glBegin(GL_POLYGON);
	glVertex2d(0.68, 0.68);
	glVertex2d(0.68, 0.8);
	glVertex2d(0.65, 0.8);
	glVertex2d(0.65, 0.68);
	glEnd();

	glColor3d(0, 0.0, 0.4);
	glBegin(GL_LINES);
	glVertex2d(0.75, -0.9);
	glVertex2d(0.75, 0.9);
	glEnd();
	glColor3d(1, 1, 0);
	glBegin(GL_POLYGON);
	glVertex2d(0.77, rightmove - 0.1);
	glVertex2d(0.77, rightmove + 0.1);
	glVertex2d(0.73, rightmove + 0.1);
	glVertex2d(0.73, rightmove - 0.1);
	glEnd();
	glColor3d(0, 0.0, 0.4);
	glBegin(GL_LINES);
	glVertex2d(0.77, rightmove);
	glVertex2d(0.73, rightmove);
	glEnd();
}

void display()
{
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();

	glFrustum(-1, 1, -1, 1, 1, 300);

	gluLookAt(eyex, eyey, eyez,   // eye coordinates
		eyex + dir[0], eyey + dir[1], eyez + dir[2],  // Center point (POI)
		0, 1, 0);

	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();

	DrawGround();
	

	SetMetalMaterial();  // הגדר חומר מתכתי לרובוט
	Body();

	glViewport(0, 0, W, 100);
	glDisable(GL_DEPTH_TEST);
	glDisable(GL_LIGHTING);
	glMatrixMode(GL_PROJECTION); // camera transformations
	glLoadIdentity();
	glOrtho(-1, 1, -1, 1, -1, 1);
	glMatrixMode(GL_MODELVIEW); // model transformations
	glLoadIdentity();

	DrawControls();

	glEnable(GL_LIGHTING);
	glEnable(GL_DEPTH_TEST);
	glViewport(0, 0, W, H);

	glutSwapBuffers();
}

void idle()
{
	sight_angle += angular_speed;

	// מחשב כיוון חדש
	dir[0] = sin(sight_angle);
	dir[2] = cos(sight_angle);

	// מעדכן מיקום לפי מהירות וכיוון
	eyex += dir[0] * speed;
	eyey += dy;  // שינוי בגובה
	eyez += dir[2] * speed;

	glutPostRedisplay();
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
void motion(int x, int y)
{
	double yy = 2.0 * ((double)(H - y) / 100.0) - 1.0;

	if (isDraggingleft)
	{
		if (yy < -0.9) yy = -0.9;
		if (yy > 0.9) yy = 0.9;
		leftmove = yy;
	}
	else if (isDraggingright)
	{
		
			if (yy < -0.9) yy = -0.9;
			if (yy > 0.9) yy = 0.9;
			rightmove = yy;
	}
	glutPostRedisplay();
}
void mouse(int button, int state, int x, int y)
{
	if (button == GLUT_LEFT_BUTTON) {
		double yy = 2.0 * ((double)(H - y) / 100.0) - 1.0; // תרגום ליחידות OpenGL
		double xx = 2.0 * ((double)x / W) - 1.0;

		if (state == GLUT_DOWN) {

			if (fabs(xx + 0.75) < 0.15 && fabs(yy - leftmove) < 0.15)
				isDraggingleft = true;


			if (fabs(xx - 0.75) < 0.15 && fabs(yy - rightmove) < 0.15)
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
	glutInitDisplayMode(GLUT_RGB | GLUT_DOUBLE | GLUT_DEPTH);
	glutInitWindowSize(600, 600);
	glutInitWindowPosition(400, 100);
	glutCreateWindow("Metal Robot with Lighting");

	glutDisplayFunc(display);
	glutIdleFunc(idle);
	glutSpecialFunc(SpecialKeys);
	glutMotionFunc(motion);
	glutMouseFunc(mouse);

	init();

	glutMainLoop();
}