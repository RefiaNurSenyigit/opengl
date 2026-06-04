#include <stdlib.h>
#include <stdio.h>
#include <GL/glut.h>

// pencere id'leri
int win1, win2;

// döndürme açýlarý
float rotX = 20.0f, rotY = -30.0f;
int lastX, lastY;
int isDragging = 0;

// 2. penceredeki aktif view
int currentView = 7;

const char* viewNames[] = {
    "Front", "Back", "Left", "Right", "Top", "Bottom", "Isometric", "Perspective"
};

// her view için arka plan rengi
float bgColors[][3] = { //renk tonlarýný yapay zekaya seçtirdim.
    {0.08f, 0.12f, 0.22f},
    {0.20f, 0.08f, 0.08f},
    {0.08f, 0.20f, 0.10f},
    {0.18f, 0.14f, 0.04f},
    {0.08f, 0.18f, 0.22f},
    {0.16f, 0.06f, 0.20f},
    {0.04f, 0.12f, 0.18f},
    {0.06f, 0.06f, 0.06f},
};

void setupLight()
{
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_NORMALIZE);
    glShadeModel(GL_SMOOTH);

    // ana ýþýk
    GLfloat pos[] = { 3.0f, 3.0f, 3.0f, 1.0f };
    GLfloat diff[] = { 1.0f, 0.95f, 0.85f, 1.0f };
    GLfloat spec[] = { 1.0f, 1.0f, 0.95f, 1.0f };
    glLightfv(GL_LIGHT0, GL_POSITION, pos);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, diff);
	glLightfv(GL_LIGHT0, GL_SPECULAR, spec); //spec yansýmayý artýrmak için

    // dolgu ýþýðý
    glEnable(GL_LIGHT1);
    GLfloat pos1[] = { -3.0f, 3.0f, -3.0f, 1.0f };
    GLfloat diff1[] = { 0.25f, 0.25f, 0.50f, 1.0f };
    glLightfv(GL_LIGHT1, GL_POSITION, pos1);
    glLightfv(GL_LIGHT1, GL_DIFFUSE, diff1);
}

void setMaterial(int win)
{
    if (win == 1) {
        // 1. pencere için altýn rengi malzeme
        GLfloat amb[] = { 0.25f, 0.15f, 0.05f, 1.0f }; //renk tonlarýný yapay zekaya seçtirdim.
        GLfloat diff[] = { 0.80f, 0.55f, 0.15f, 1.0f };
        GLfloat spec[] = { 1.00f, 0.85f, 0.40f, 1.0f };
        glMaterialfv(GL_FRONT, GL_AMBIENT, amb);
        glMaterialfv(GL_FRONT, GL_DIFFUSE, diff);
        glMaterialfv(GL_FRONT, GL_SPECULAR, spec);
        glMaterialf(GL_FRONT, GL_SHININESS, 10.0f);
    }
    else {
        // 2. pencerede view'a göre renk deðiþiyor
        float t = (float)currentView / 7.0f; //maviden pembeye geçiyor yavaþ yavaþ
        GLfloat amb[] = { 0.05f + t * 0.15f, 0.05f, 0.15f - t * 0.1f, 1.0f };
        GLfloat diff[] = { 0.20f + t * 0.30f, 0.35f, 0.80f - t * 0.4f, 1.0f };
        GLfloat spec[] = { 0.9f, 0.9f, 0.95f, 1.0f };
        glMaterialfv(GL_FRONT, GL_AMBIENT, amb);
        glMaterialfv(GL_FRONT, GL_DIFFUSE, diff);
        glMaterialfv(GL_FRONT, GL_SPECULAR, spec);
        glMaterialf(GL_FRONT, GL_SHININESS, 100.0f); //0-128 arasý deðer alýyor ama 10 ile 128 arasýnda bi fark göremedim.
    }
}

void my_display1()
{
    glClearColor(0.07f, 0.07f, 0.10f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glLoadIdentity();
    gluLookAt(
        0, 0, 4, //konum
        0, 0, 0, //bakýlalcak yer
		0, 1, 0 //yukarý yön
    );

    // fare ile döndürme uygula
    glRotatef(rotX, 1, 0, 0);
    glRotatef(rotY, 0, 1, 0);

    setMaterial(1);
    glutSolidTeapot(0.42); //cep boy, her yerde çay içebilmek için

    glutSwapBuffers();
}

void my_reshape1(int w, int h)
{
    if (h == 0) h = 1;
	glViewport(0, 0, w, h); // tüm pencereyi kullan
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0, (double)w / h, 0.1, 100.0); 
    glMatrixMode(GL_MODELVIEW);
}

void mouse1(int button, int state, int x, int y)
{
	// tüm tuþlar ayný þeyi yapýyor, hepsini kullanmak istedim
    if (button == GLUT_LEFT_BUTTON || button == GLUT_RIGHT_BUTTON || button == GLUT_MIDDLE_BUTTON) {
		if (state == GLUT_DOWN) { // GLUT_DOWN = tuþa basýldý
            isDragging = 1;
            lastX = x;
            lastY = y;
        }
        else {
            isDragging = 0;
        }
    }
}

void my_motion1(int x, int y)
{
    if (!isDragging) return;

    rotY += (x - lastX) * 0.42f; //hassasiyet derecesine göre (0.42f)
    rotX += (y - lastY) * 0.42f;
    lastX = x;
    lastY = y;

	glutSetWindow(win1); //aktif pencereyi 1. pencere yap
	glutPostRedisplay(); //ekraný yeniden çizmek için
}

void applyView(int v)
{
    glLoadIdentity();
    switch (v) {
    case 0: gluLookAt(0, 0, 4, 0, 0, 0, 0, 1, 0);  break; // ön
    case 1: gluLookAt(0, 0, -4, 0, 0, 0, 0, 1, 0);  break; // arka
    case 2: gluLookAt(-4, 0, 0, 0, 0, 0, 0, 1, 0);  break; // sol
    case 3: gluLookAt(4, 0, 0, 0, 0, 0, 0, 1, 0);  break; // sað
    case 4: gluLookAt(0, 4, 0, 0, 0, 0, 0, 0, -1); break; // üst
    case 5: gluLookAt(0, -4, 0, 0, 0, 0, 0, 0, 1);  break; // alt
    case 6: gluLookAt(2.5, 2.5, 2.5, 0, 0, 0, 0, 1, 0); break; // izometrik
    default: gluLookAt(3, 1.5, 3, 0, 0, 0, 0, 1, 0);  break; // perspektif
    }
}

void my_display2()
{
    float* bg = bgColors[currentView];
	glClearColor(bg[0], bg[1], bg[2], 1.0f); // arka plan rengini view'a göre ayarla
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    applyView(currentView);
    setMaterial(2);
    glutSolidTeapot(1.0);

    glutSwapBuffers();
}

void my_reshape2(int w, int h)
{
    if (h == 0) h = 1;
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0, (double)w / h, 0.1, 100.0);
    glMatrixMode(GL_MODELVIEW);
}

void my_menuHandler(int value)
{
    currentView = value;
    glutSetWindow(win2);
    glutPostRedisplay();
}

void my_keyboard(unsigned char key, int x, int y)
{
    if (key == 27) exit(0);
}

int main(int argc, char** argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);

    // 1. pencere - fare ile döndürme
    glutInitWindowSize(600, 600);
    glutInitWindowPosition(80, 100);
    win1 = glutCreateWindow("Window 1");
    glutDisplayFunc(my_display1);
    glutReshapeFunc(my_reshape1);
    glutMouseFunc(mouse1);
    glutMotionFunc(my_motion1);
    glutKeyboardFunc(my_keyboard);
    setupLight();

    // 2. pencere - sað týk menüsü
    glutInitWindowSize(600, 600);
    glutInitWindowPosition(720, 100);
    win2 = glutCreateWindow("Window 2");
    glutDisplayFunc(my_display2);
    glutReshapeFunc(my_reshape2);
    glutKeyboardFunc(my_keyboard);
    setupLight();

    // menüyü oluþtur ve sað týka baðla
    glutCreateMenu(my_menuHandler);
    for (int i = 0; i < 8; i++)
        glutAddMenuEntry(viewNames[i], i);
    glutAttachMenu(GLUT_RIGHT_BUTTON);

    glutMainLoop();
    return 0;
}