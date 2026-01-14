// ---------------------------------- library
#include <GL/freeglut.h>
#include <cmath>
#include <iostream>

// -- global variabel
const float PI = 3.14159265f;
const float MOVE_SPEED = 0.005f; 
const float MOUSE_SENSITIVITY = 0.002f;

float angle = 0.0f;

float cameraPosX = 0.0f, cameraPosY = 3.0f, cameraPosZ = 8.0f;
float cameraYaw = 0.0f, cameraPitch = -20.0f;

int lastMouseX = 0, lastMouseY = 0;
bool mouseActive = false;

bool keys[256] = {false};
int windowWidth = 1200, windowHeight = 800;

float xPos = 1.0; 
float yPos = 1.0; 
float scaleFactor = 1.0; 
float bookshelfScale = 1.0f;

//KURSI TRANSFORM 
float chairPosX = 1.5f;
float chairPosY = 0.0f;
float chairPosZ = 1.5f;

float chairRotationY = 0.0f; // rotasi sumbu Y (berputar kiri-kanan)

bool lightingEnabled = true;
int lightMode = 1;
bool isDirectional = false;
bool isSpotlight = false;
float spotCutoff = 45.0f;
float spotExponent = 2.0f;
float linearAttenuation = 0.0f;
bool isShiny = true;

// fungsi pencahayaan
void initLighting() {
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT, GL_AMBIENT_AND_DIFFUSE);
    glShadeModel(GL_SMOOTH);

    GLfloat mat_specular[] = {1.0f, 1.0f, 1.0f, 1.0f};
    GLfloat mat_shininess[] = {50.0f};
    glMaterialfv(GL_FRONT, GL_SPECULAR, mat_specular);
    glMaterialfv(GL_FRONT, GL_SHININESS, mat_shininess);
}

void updateLightingLogic() {
    glEnable(GL_LIGHTING);

    GLfloat val_ambient[]  = {0.5f, 0.5f, 0.5f, 1.0f};
	GLfloat val_diffuse[]  = {0.55f, 0.55f, 0.55f, 1.0f};
	GLfloat val_specular[] = {0.2f, 0.2f, 0.2f, 1.0f};
    GLfloat val_black[]    = {0.0f, 0.0f, 0.0f, 1.0f}; 

    if (lightingEnabled) {
        if (lightMode == 1) { 
            glLightfv(GL_LIGHT0, GL_AMBIENT, val_ambient);
            glLightfv(GL_LIGHT0, GL_DIFFUSE, val_diffuse);
            glLightfv(GL_LIGHT0, GL_SPECULAR, val_specular);
        } else {
             glLightfv(GL_LIGHT0, GL_AMBIENT, val_ambient);
             glLightfv(GL_LIGHT0, GL_DIFFUSE, val_diffuse);
             glLightfv(GL_LIGHT0, GL_SPECULAR, val_specular);
        }
    } else {
        glLightfv(GL_LIGHT0, GL_AMBIENT, val_black);
        glLightfv(GL_LIGHT0, GL_DIFFUSE, val_black);
        glLightfv(GL_LIGHT0, GL_SPECULAR, val_black);
    }

    GLfloat w_component = isDirectional ? 0.0f : 1.0f;
    GLfloat light_pos[] = {0.0f, 2.05f, 0.0f, w_component}; 
    glLightfv(GL_LIGHT0, GL_POSITION, light_pos);

    GLfloat spotDir[] = {0.0f, -1.0f, 0.0f}; 
    glLightfv(GL_LIGHT0, GL_SPOT_DIRECTION, spotDir);
    
    glLightf(GL_LIGHT0, GL_SPOT_CUTOFF, spotCutoff);
    glLightf(GL_LIGHT0, GL_SPOT_EXPONENT, spotExponent);
    
    glLightf(GL_LIGHT0, GL_CONSTANT_ATTENUATION, 1.0f);
    glLightf(GL_LIGHT0, GL_LINEAR_ATTENUATION, 0.09f);
    glLightf(GL_LIGHT0, GL_QUADRATIC_ATTENUATION, 0.032f);

    if (isShiny) {
        GLfloat mat_spec[] = {1.0f, 1.0f, 1.0f, 1.0f};
        glMaterialfv(GL_FRONT, GL_SPECULAR, mat_spec);
    } else {
        GLfloat mat_spec[] = {0.0f, 0.0f, 0.0f, 1.0f};
        glMaterialfv(GL_FRONT, GL_SPECULAR, mat_spec);
    }
}
// FUNGSI KUBUS
void drawCube(float width, float height, float depth) {
    glPushMatrix();
    glScalef(width, height, depth);
    glutSolidCube(3.0f);
    glPopMatrix();
}

void drawFloor() {
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 1.0f, 0.0f); 
    
    // Warna Cokelat Kayu
    glColor3f(0.55f, 0.35f, 0.15f); 
    
    glVertex3f(-7.0f, 0.0f, -7.0f);
    glVertex3f(-7.0f, 0.0f, 7.0f);
    glVertex3f(7.0f, 0.0f, 7.0f);
    glVertex3f(7.0f, 0.0f, -7.0f);
    glEnd();

}

void drawCarpet() {
    glPushMatrix();

    // posiis karpet
    glTranslatef(0.0f, 0.02f, 0.5f);

    float width  = 8.5f;
    float depth  = 6.0f;
    float height = 0.08f;

    // Warna karpet (merah maroon lembut)
    glColor3f(0.55f, 0.15f, 0.18f);

    // BAGIAN ATAS
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 1.0f, 0.0f);
    glVertex3f(-width/2, height, -depth/2);
    glVertex3f( width/2, height, -depth/2);
    glVertex3f( width/2, height,  depth/2);
    glVertex3f(-width/2, height,  depth/2);
    glEnd();

    //BAGIAN BAWAH
    glBegin(GL_QUADS);
    glNormal3f(0.0f, -1.0f, 0.0f);
    glVertex3f(-width/2, 0.0f,  depth/2);
    glVertex3f( width/2, 0.0f,  depth/2);
    glVertex3f( width/2, 0.0f, -depth/2);
    glVertex3f(-width/2, 0.0f, -depth/2);
    glEnd();

    //SISI DEPAN
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 0.0f, 1.0f);
    glVertex3f(-width/2, 0.0f, depth/2);
    glVertex3f( width/2, 0.0f, depth/2);
    glVertex3f( width/2, height, depth/2);
    glVertex3f(-width/2, height, depth/2);
    glEnd();

    //SISI BELAKANG
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 0.0f, -1.0f);
    glVertex3f(-width/2, 0.0f, -depth/2);
    glVertex3f(-width/2, height, -depth/2);
    glVertex3f( width/2, height, -depth/2);
    glVertex3f( width/2, 0.0f, -depth/2);
    glEnd();

    // SISI KIRI 
    glBegin(GL_QUADS);
    glNormal3f(-1.0f, 0.0f, 0.0f);
    glVertex3f(-width/2, 0.0f, -depth/2);
    glVertex3f(-width/2, 0.0f,  depth/2);
    glVertex3f(-width/2, height,  depth/2);
    glVertex3f(-width/2, height, -depth/2);
    glEnd();

    //  SISI KANAN 
    glBegin(GL_QUADS);
    glNormal3f(1.0f, 0.0f, 0.0f);
    glVertex3f(width/2, 0.0f, -depth/2);
    glVertex3f(width/2, height, -depth/2);
    glVertex3f(width/2, height,  depth/2);
    glVertex3f(width/2, 0.0f,  depth/2);
    glEnd();

    glPopMatrix();
}
	

void drawWalls() {
    float wallHeight = 10.0f;
    float roomSize = 7.0f;

    GLfloat matteMaterial[] = {0.0f, 0.0f, 0.0f, 1.0f};
    glMaterialfv(GL_FRONT, GL_SPECULAR, matteMaterial);

    glBegin(GL_QUADS);

    // 1. TEMBOK BELAKANG (titik -Z)
    glColor3f(0.78f, 0.85f, 0.80f);  
    
    glNormal3f(0.0f, 0.0f, 1.0f); 
    glVertex3f(-roomSize, 0.0f, -roomSize);
    glVertex3f(roomSize, 0.0f, -roomSize);
    glVertex3f(roomSize, wallHeight, -roomSize);
    glVertex3f(-roomSize, wallHeight, -roomSize);

    // 2. TEMBOK KIRI (titik X dengan nilai positif)
    glColor3f(0.70f, 0.76f, 0.72f); 
    
    glNormal3f(1.0f, 0.0f, 0.0f); 
    glVertex3f(-roomSize, 0.0f, roomSize);
    glVertex3f(-roomSize, 0.0f, -roomSize);
    glVertex3f(-roomSize, wallHeight, -roomSize);
    glVertex3f(-roomSize, wallHeight, roomSize);

    // 3. TEMBOK KANAN (titik X dengan nilai positif)
    glColor3f(0.70f, 0.76f, 0.72f); 

    glNormal3f(-1.0f, 0.0f, 0.0f); 
    glVertex3f(roomSize, 0.0f, -roomSize);
    glVertex3f(roomSize, 0.0f, roomSize);
    glVertex3f(roomSize, wallHeight, roomSize);
    glVertex3f(roomSize, wallHeight, -roomSize);
    
    glEnd();
    
    // Kembalikan sifat specular ke default (mengkilap) untuk objek lain
    GLfloat shinyMaterial[] = {1.0f, 1.0f, 1.0f, 1.0f};
    glMaterialfv(GL_FRONT, GL_SPECULAR, shinyMaterial);
}

// ---------------------- Fungsi objek tambahan
void drawAtap() {
    float AtapHeight = 10.0f;
    float roomSize = 7.0f;

    glBegin(GL_QUADS);
    glNormal3f(0.0f, -1.0f, 0.0f);
    glColor3f(0.9f, 0.9f, 0.9f);

    glVertex3f(-roomSize, AtapHeight, -roomSize);
    glVertex3f(roomSize, AtapHeight, -roomSize);
    glVertex3f(roomSize, AtapHeight, roomSize);
    glVertex3f(-roomSize, AtapHeight, roomSize);
    glEnd();
}
void drawFloorLamp() {
    glPushMatrix();
    glTranslatef(0.0f, 6.5f, 0.0f);
    // ----- KAP -----
    if(lightingEnabled) {
        GLfloat emission[] = {0.9f, 0.9f, 0.1f, 1.0f};
        glMaterialfv(GL_FRONT, GL_EMISSION, emission);
        glColor3f(1.0f, 1.0f, 0.0f); 
    
        
    } else {
        GLfloat no_emission[] = {0.0f, 0.0f, 0.0f, 1.0f};
        glMaterialfv(GL_FRONT, GL_EMISSION, no_emission);
        
    }
 glColor3f(0.5f, 0.5f, 0.5f);
    glPushMatrix();
        glTranslatef(0.0f, 3.0f, 3.0f);
        glRotatef(-90, 1, 0, 0);
        glutSolidCylinder(1.0, 0.5, 32, 8); 
    glPopMatrix();
    
    GLfloat reset_emission[] = {0.0f, 0.0f, 0.0f, 1.0f};
    glMaterialfv(GL_FRONT, GL_EMISSION, reset_emission);

    glPopMatrix();
}

void drawCoverLamp(){
	glColor3f(0.55f, 0.35f, 0.15f);
    glPushMatrix();
   
        glTranslatef(0.0f, 9.6f, 3.0f);
        glRotatef(-90, 1, 0, 0);
        glutSolidCylinder(1.1, 0.5, 32, 8); 
    glPopMatrix();
}

void drawFloorLamp2() {
    glPushMatrix();
    glTranslatef(0.0f, 6.5f, 0.0f);
    // ----- KAP -----
    if(lightingEnabled) {
        GLfloat emission[] = {0.9f, 0.9f, 0.1f, 1.0f};
        glMaterialfv(GL_FRONT, GL_EMISSION, emission);
        glColor3f(1.0f, 1.0f, 0.0f); 
    
        
    } else {
        GLfloat no_emission[] = {0.0f, 0.0f, 0.0f, 1.0f};
        glMaterialfv(GL_FRONT, GL_EMISSION, no_emission);
        
    }
 glColor3f(0.5f, 0.5f, 0.5f);
    glPushMatrix();
        glTranslatef(0.0f, 3.0f, -2.0f);
        glRotatef(-90, 1, 0, 0);
        glutSolidCylinder(1.0, 0.5, 32, 8); 
    glPopMatrix();
    
    

    GLfloat reset_emission[] = {0.0f, 0.0f, 0.0f, 1.0f};
    glMaterialfv(GL_FRONT, GL_EMISSION, reset_emission);

    glPopMatrix();
}

void drawCoverLamp2(){
	glColor3f(0.55f, 0.35f, 0.15f);
    glPushMatrix();
        glTranslatef(0.0f, 9.6f, -2.0f);
        glRotatef(-90, 1, 0, 0);
        glutSolidCylinder(1.1, 0.5, 32, 8); 
    glPopMatrix();
}

void drawChair() {   //Sani
    glPushMatrix();
	
	GLfloat matteMaterial[] = {0.0f, 0.0f, 0.0f, 1.0f}; 
    glMaterialfv(GL_FRONT, GL_SPECULAR, matteMaterial);

    // POSISI KURSI
	glTranslatef(chairPosX, chairPosY, chairPosZ); // POSISI
    glRotatef(chairRotationY, 0.0f, 1.0f, 0.0f);   // ROTASI
    glTranslatef(0.0f, -0.4f, 0.0f);           

	 
    // 1. DUDUKAN KURSI (SEAT)
    glColor3f(0.45f, 0.25f, 0.1f); 
    glPushMatrix();
        glTranslatef(0.0f, 0.8f, 0.0f); 
        glScalef(1.4f, 0.2f, 1.4f);     
        glutSolidCube(1.0f);
    glPopMatrix();

    // 2. SANDARAN PUNGGUNG
    glColor3f(0.40f, 0.22f, 0.1f);
    glPushMatrix();
        glTranslatef(0.0f, 1.5f, -0.6f); 
        glScalef(1.4f, 1.2f, 0.2f);      
        glutSolidCube(1.0f);
    glPopMatrix();

    // 3. KAKI KURSI BAWAH 
    glColor3f(0.1f, 0.1f, 0.1f); 

    float legHeight = 0.8f;
    float offset = 0.6f; 

    for (int x = -1; x <= 1; x += 2) {
        for (int z = -1; z <= 1; z += 2) {
            glPushMatrix();
                
                glTranslatef(x * offset, legHeight / 2.0f, z * offset);
                glRotatef(-90, 1, 0, 0); 
                glutSolidCylinder(0.08f, legHeight, 16, 4);
            glPopMatrix();
        }
    }

    // 4. TIANG TANGAN DEPAN
    float armPoleHeight = 0.6f; 
    
    // Tiang Depan Kiri
    glPushMatrix();
        glTranslatef(-offset, 0.9f, offset); 
        glRotatef(-90, 1, 0, 0);
        glutSolidCylinder(0.08f, armPoleHeight, 16, 4);
    glPopMatrix();

    // Tiang Depan Kanan
    glPushMatrix();
        glTranslatef(offset, 0.9f, offset);
        glRotatef(-90, 1, 0, 0);
        glutSolidCylinder(0.08f, armPoleHeight, 16, 4);
    glPopMatrix();

    // 5. BALOK SENDERAN TANGAN
    glColor3f(0.40f, 0.22f, 0.1f);

    // Senderan Kiri
    glPushMatrix();
        glTranslatef(-offset, 1.5f, 0.0f); 
        glScalef(0.15f, 0.1f, 1.4f); 
        glutSolidCube(1.0f);
    glPopMatrix();

    // Senderan Kanan
    glPushMatrix();
        glTranslatef(offset, 1.5f, 0.0f);
        glScalef(0.15f, 0.1f, 1.4f);
        glutSolidCube(1.0f);
    glPopMatrix();

    glPopMatrix();
}

// Fungsi untuk menggambar satu baris buku
void drawRowOfBooks(float startX, float startY, float cellWidth, float cellHeight) {   //Sani
    float bookThick = 0.15f; // Ketebalan buku
    float currentX = startX - (cellWidth / 2.0f) + 0.2f; 
    float endX = startX + (cellWidth / 2.0f) - 0.2f;     

    int colorPattern = 0; 

    while (currentX < endX) {
        float bookHeight = cellHeight * 0.8f; 
        
        if (colorPattern % 2 == 0) bookHeight *= 0.9f; 

        glPushMatrix();

        glTranslatef(currentX, startY + (bookHeight / 2.0f) + 0.15f, 0.0f);
        
        // Pola Warna Buku (Merah, Hijau, Biru, Kuning bergantian)
        if (colorPattern % 4 == 0) glColor3f(0.8f, 0.2f, 0.2f);      // Merah
        else if (colorPattern % 4 == 1) glColor3f(0.2f, 0.6f, 0.2f); // Hijau
        else if (colorPattern % 4 == 2) glColor3f(0.2f, 0.2f, 0.8f); // Biru
        else glColor3f(0.8f, 0.7f, 0.2f);                            // Kuning Emas

        glScalef(bookThick, bookHeight, 0.8f);
        glutSolidCube(1.0f);
        glPopMatrix();

        currentX += bookThick + 0.02f; 
        colorPattern++;
    }
}
// Fungsi buku khusus rak belakang (Warna Beda: Cyan, Ungu, Oranye, Abu)
void drawRowOfBooksBack(float startX, float startY, float cellWidth, float cellHeight) {  //Sani
    float bookThick = 0.15f; 
    float currentX = startX - (cellWidth / 2.0f) + 0.2f; 
    float endX = startX + (cellWidth / 2.0f) - 0.2f;     

    int colorPattern = 0; 

    while (currentX < endX) {
        float bookHeight = cellHeight * 0.8f; 
        if (colorPattern % 2 != 0) bookHeight *= 0.85f; // Variasi tinggi

        glPushMatrix();
        glTranslatef(currentX, startY + (bookHeight / 2.0f) + 0.15f, 0.0f);
        
        // PALET WARNA BARU (Beda dari yang kiri)
        if (colorPattern % 4 == 0) glColor3f(0.2f, 0.8f, 0.8f);      // Cyan / Biru Langit
        else if (colorPattern % 4 == 1) glColor3f(0.8f, 0.2f, 0.8f); // Magenta / Ungu
        else if (colorPattern % 4 == 2) glColor3f(0.9f, 0.5f, 0.1f); // Oranye
        else glColor3f(0.4f, 0.4f, 0.45f);                           // Abu-abu kebiruan

        glScalef(bookThick, bookHeight, 0.8f); 
        glutSolidCube(1.0f);
        glPopMatrix();

        currentX += bookThick + 0.02f; 
        colorPattern++;
    }
}

// Fungsi buku KHUSUS rak belakang/kanan (Warna Dingin: Biru, Cyan, Ungu) Sani
void drawRowOfBooks_Cool(float startX, float startY, float cellWidth, float cellHeight) {
    float bookThick = 0.15f; 
    float currentX = startX - (cellWidth / 2.0f) + 0.2f; 
    float endX = startX + (cellWidth / 2.0f) - 0.2f;     

    int colorPattern = 0; 

    while (currentX < endX) {
        float bookHeight = cellHeight * 0.8f; 
        
        // Sedikit variasi tinggi
        if (colorPattern % 3 == 0) bookHeight *= 0.85f; 

        glPushMatrix();
        glTranslatef(currentX, startY + (bookHeight / 2.0f) + 0.15f, 0.0f);
        
        //PALET WARNA BEDA (NUANSA DINGIN)
        if (colorPattern % 3 == 0)      glColor3f(0.2f, 0.2f, 0.8f); // Biru Tua
        else if (colorPattern % 3 == 1) glColor3f(0.2f, 0.8f, 0.9f); // Cyan / Biru Langit
        else                            glColor3f(0.6f, 0.2f, 0.8f); // Ungu

        glScalef(bookThick, bookHeight, 0.8f); 
        glutSolidCube(1.0f);
        glPopMatrix();

        currentX += bookThick + 0.02f; 
        colorPattern++;
    }
}
void drawBookshelfCubes(float scaleX, float scaleY, float scaleZ) {   //Ainun
    glPushMatrix();

    // POSISI RAK 
    glTranslatef(-6.0f, 0.0f, 0.0f); 
    glRotatef(90.0f, 0.0f, 1.0f, 0.0f);

    glScalef(bookshelfScale, bookshelfScale, bookshelfScale);
    
    // DIMENSI RAK
    float width = 6.0f;    
    float height = 3.0f;   
    float depth = 1.0f;    
    float thickness = 0.15f;

    int columns = 3;       
    int levels = 2;        

    float shelfHeight = height / levels;
    float spacingX = width / columns;

    for (int l = 0; l < levels; l++) {      
        for (int c = 0; c < columns; c++) {  
            
            float cellCenterX = -width/2.0f + (c * spacingX) + (spacingX / 2.0f);
            
            float cellBottomY = l * shelfHeight;

            drawRowOfBooks(cellCenterX, cellBottomY, spacingX, shelfHeight);
        }
    }
	//bagian luar
    glColor3f(0.45f, 0.25f, 0.10f);

    // Kiri
    glPushMatrix();
        glTranslatef(-width/2, height/2, 0.0f);
        glScalef(thickness, height, depth);
        glutSolidCube(1.0f);
    glPopMatrix();

    // Kanan
    glPushMatrix();
        glTranslatef(width/2, height/2, 0.0f);
        glScalef(thickness, height, depth);
        glutSolidCube(1.0f);
    glPopMatrix();

    // Atas
    glPushMatrix();
        glTranslatef(0.0f, height, 0.0f);
        glScalef(width + thickness, thickness, depth);
        glutSolidCube(1.0f);
    glPopMatrix();

    // Bawah
    glPushMatrix();
        glTranslatef(0.0f, thickness/2, 0.0f);
        glScalef(width + thickness, thickness, depth);
        glutSolidCube(1.0f);
    glPopMatrix();

    // Sekat Horizontal bagian tengah
    glColor3f(0.98f, 0.95f, 0.85f);
    for (int i = 1; i < levels; i++) {
        glPushMatrix();
            glTranslatef(0.0f, i * shelfHeight, 0.0f);
            glScalef(width, thickness, 1.0f);
            glutSolidCube(1.0f);
        glPopMatrix();
    }

    // Sekat Vertikal bagian tengah
    glColor3f(0.98f, 0.95f, 0.85f);
    for (int c = 1; c < columns; c++) {
        glPushMatrix();
            glTranslatef(-width/2 + c * spacingX, height/2, 0.0f);
            glScalef(thickness, height - thickness, 1.0f);
            glColor3f(0.90f, 0.90f, 0.90f);
            glutSolidCube(1.0f);
        glPopMatrix();
    }

    glPopMatrix();
}


void seat() {  //Ainun
    // 1. papan bagian bawah
    glColor3f(0.40f, 0.40f, 0.45f); 
    
    glPushMatrix();
        glTranslatef(0.0, 0.7, -6.5);
        drawCube(5.0, 0.55, 0.50); 
    glPopMatrix();
    
    // 2. papan bagian atas
    glColor3f(0.35f, 0.20f, 0.10f); 

    glPushMatrix();
        glTranslatef(0.0f, 2.0f, -6.5f);   
        drawCube(4.5f, 0.3f, 0.55f); 
    glPopMatrix();
    
}

 void rakBookLeft4(){   //Ainun
    glPushMatrix();
    glTranslatef(-5.5f, 2.5f, -6.4f);  
    glRotatef(1.0f, 0.0f, 1.0f, 0.0f);
    
    // Setup Dimensi
    float width = 2.0f; 
    float height = 5.5f; 
    float depth = 1.0f; 
    float thickness = 0.15f;
    int levels = 4; 
    float shelfHeight = height / levels;

    // ISI BUKU DENGAN WARNA "COOL" 
    for (int i = 0; i < levels; i++) {
        drawRowOfBooks_Cool(0.0f, i * shelfHeight, width, shelfHeight);
    }
    // ------------------------------------
    
    glColor3f(0.45f, 0.25f, 0.10f); // Warna Kayu Rak
    
    // Kiri rangka luar
    glPushMatrix(); 
        glTranslatef(-width/2, height/2, 0.0f); 
        glScalef(thickness, height, depth); 
        glutSolidCube(1.0f); 
    glPopMatrix();
    
    // Kanan rangka luar
    glPushMatrix(); 
        glTranslatef(width/2, height/2, 0.0f); 
        glScalef(thickness, height, depth); 
        glutSolidCube(1.0f); 
    glPopMatrix();
    
    // Atas rangka luar
    glPushMatrix(); 
        glTranslatef(0.0f, height, 0.0f); 
        glScalef(width + thickness, thickness, depth); 
        glutSolidCube(1.0f); 
    glPopMatrix();
    
    // Bawah rangka luar
    glPushMatrix(); 
        glTranslatef(0.0f, thickness/2, 0.0f); 
        glScalef(width + thickness, thickness, depth); 
        glutSolidCube(1.0f); 
    glPopMatrix();
    
    // Sekat Horizontal bagian tengah
    glColor3f(0.98f, 0.95f, 0.85f); // Warna Sekat
    for (int i = 1; i < levels; i++) {
        glPushMatrix(); 
            glTranslatef(0.0f, i * shelfHeight, 0.0f); 
            glScalef(width, thickness, 1.0f); 
            glutSolidCube(1.0f); 
        glPopMatrix();
    }
    glPopMatrix();
}
 
 void rakBookLeft3(){
    glPushMatrix();
    glTranslatef(-3.3f, 2.5f, -6.4f); 
    glRotatef(1.0f, 0.0f, 1.0f, 0.0f);
    
    float width = 2.0f; float height = 4.0f; float depth = 1.0f; float thickness = 0.15f;
    int levels = 3; float shelfHeight = height / levels;

    // --- ISI BUKU COOL ---
    for (int i = 0; i < levels; i++) {
        drawRowOfBooks_Cool(0.0f, i * shelfHeight, width, shelfHeight);
    }
    // ---------------------

    glColor3f(0.45f, 0.25f, 0.10f);
    glPushMatrix(); glTranslatef(-width/2, height/2, 0.0f); glScalef(thickness, height, depth); glutSolidCube(1.0f); glPopMatrix();
    glPushMatrix(); glTranslatef(width/2, height/2, 0.0f); glScalef(thickness, height, depth); glutSolidCube(1.0f); glPopMatrix();
    glPushMatrix(); glTranslatef(0.0f, height, 0.0f); glScalef(width + thickness, thickness, depth); glutSolidCube(1.0f); glPopMatrix();
    glPushMatrix(); glTranslatef(0.0f, thickness/2, 0.0f); glScalef(width + thickness, thickness, depth); glutSolidCube(1.0f); glPopMatrix();

    glColor3f(0.98f, 0.95f, 0.85f);
    for (int i = 1; i < levels; i++) {
        glPushMatrix(); glTranslatef(0.0f, i * shelfHeight, 0.0f); glScalef(width, thickness, 1.0f); glutSolidCube(1.0f); glPopMatrix();
    }
    glPopMatrix();
}
 
 void rakBookRight4(){
    glPushMatrix();
    
    glTranslatef(5.5f, 2.5f, -6.4f); 
    glRotatef(1.0f, 0.0f, 1.0f, 0.0f);
    
    float width = 2.0f;    
    float height = 5.5f;   
    float depth = 1.0f;    
    float thickness = 0.15f;
    int columns = 1;       
    int levels = 4;        
    float shelfHeight = height / levels;

    // --- ISI BUKU ---
    for (int i = 0; i < levels; i++) {
        drawRowOfBooksBack(0.0f, i * shelfHeight, width, shelfHeight);
    }
    // ----------------

    glColor3f(0.45f, 0.25f, 0.10f);

    glPushMatrix(); glTranslatef(-width/2, height/2, 0.0f); glScalef(thickness, height, depth); glutSolidCube(1.0f); glPopMatrix();
    glPushMatrix(); glTranslatef(width/2, height/2, 0.0f); glScalef(thickness, height, depth); glutSolidCube(1.0f); glPopMatrix();
    glPushMatrix(); glTranslatef(0.0f, height, 0.0f); glScalef(width + thickness, thickness, depth); glutSolidCube(1.0f); glPopMatrix();
    glPushMatrix(); glTranslatef(0.0f, thickness/2, 0.0f); glScalef(width + thickness, thickness, depth); glutSolidCube(1.0f); glPopMatrix();

    glColor3f(0.98f, 0.95f, 0.85f); 
    for (int i = 1; i < levels; i++) {
        glPushMatrix(); glTranslatef(0.0f, i * shelfHeight, 0.0f); glScalef(width, thickness, 1.0f); glutSolidCube(1.0f); glPopMatrix();
    }
    glPopMatrix();
}
 
 void rakBookRight3(){
    glPushMatrix();
    
    glTranslatef(3.3f, 2.5f, -6.4f); 
    glRotatef(1.0f, 0.0f, 1.0f, 0.0f);
    
    float width = 2.0f; 
    float height = 4.0f; 
    float depth = 1.0f; 
    float thickness = 0.15f;
    int columns = 1;       
    int levels = 3;        
    float shelfHeight = height / levels;

    // --- ISI BUKU ---
    for (int i = 0; i < levels; i++) {
        drawRowOfBooksBack(0.0f, i * shelfHeight, width, shelfHeight);
    }

    glColor3f(0.45f, 0.25f, 0.10f);

    glPushMatrix(); glTranslatef(-width/2, height/2, 0.0f); glScalef(thickness, height, depth); glutSolidCube(1.0f); glPopMatrix();
    glPushMatrix(); glTranslatef(width/2, height/2, 0.0f); glScalef(thickness, height, depth); glutSolidCube(1.0f); glPopMatrix();
    glPushMatrix(); glTranslatef(0.0f, height, 0.0f); glScalef(width + thickness, thickness, depth); glutSolidCube(1.0f); glPopMatrix();
    glPushMatrix(); glTranslatef(0.0f, thickness/2, 0.0f); glScalef(width + thickness, thickness, depth); glutSolidCube(1.0f); glPopMatrix();

    glColor3f(0.98f, 0.95f, 0.85f); 
    for (int i = 1; i < levels; i++) {
        glPushMatrix(); glTranslatef(0.0f, i * shelfHeight, 0.0f); glScalef(width, thickness, 1.0f); glutSolidCube(1.0f); glPopMatrix();
    }
    glPopMatrix();
}

// ================= DECORATIONS =================
void plant() { //Khansa
    glPushMatrix();
    glTranslatef(5, 0, 2);
    
    // Pot
    glColor3f(0.4, 0.25, 0.15);
    glPushMatrix();
    glScalef(0.6, 0.5, 0.6);
    glutSolidCube(1);
    glPopMatrix();
    
    // Plant stem
    glColor3f(0.2, 0.6, 0.2);
    glPushMatrix();
    glTranslatef(0, 0.8, 0);
    glScalef(0.05, 0.8, 0.05);
    glutSolidCube(1);
    glPopMatrix();
    
    // Leaves
    for (int i = 0; i < 4; i++) {
        glPushMatrix();
        glRotatef(i*90, 0, 1, 0);
        glTranslatef(0.2, 1.2, 0);
        glRotatef(45, 0, 0, 1);
        glScalef(0.4, 0.2, 0.4);
        glutSolidSphere(1, 8, 8);
        glPopMatrix();
    }
    
    glPopMatrix();
}

void painting() { //Khansa
    glPushMatrix();
    glTranslatef(0, 8, -6.95); //posisi
    
    // Frame
    glColor3f(0.7, 0.5, 0.3);
    glPushMatrix();
    glScalef(2, 1.5, 0.05);
    glutSolidCube(1.5);
    glPopMatrix();
    
    // Canvas
    glColor3f(0.95, 0.9, 0.7);
    glPushMatrix();
    glTranslatef(0, 0, 0.03);
    glScalef(1.8, 1.3, 0.01);
    glutSolidCube(1.5);
    glPopMatrix();
    
    // Simple painting design
    glDisable(GL_LIGHTING);
    glBegin(GL_QUADS);
    glColor3f(0.3, 0.5, 0.8);
    glVertex3f(-0.8, 0.3, 0.04);
    glVertex3f(0.8, 0.3, 0.04);
    glColor3f(0.2, 0.4, 0.7);
    glVertex3f(0.8, -0.3, 0.04);
    glVertex3f(-0.8, -0.3, 0.04);
    
    glColor3f(0.9, 0.7, 0.2);
    glVertex3f(-0.3, 0.6, 0.05);
    glVertex3f(0.3, 0.6, 0.05);
    glVertex3f(0.3, 0.4, 0.05);
    glVertex3f(-0.3, 0.4, 0.05);
    glEnd();
    glEnable(GL_LIGHTING);
    
    glPopMatrix();
}
void window() {  //Khansa
    glPushMatrix();
    glTranslatef(6.95, 5, 0); // Right wall
    
    // Window frame
    glColor3f(0.6, 0.45, 0.3);
    glPushMatrix();
    glScalef(0.1, 3, 2);
    glutSolidCube(1);
    glPopMatrix();
    
    // Glass
    glColor3f(0.7, 0.8, 0.9);
    glPushMatrix();
    glTranslatef(0.06, 0, 0);
    glScalef(0.01, 2.5, 1.5);
    glutSolidCube(1);
    glPopMatrix();
    
    // Window cross
    glColor3f(0.4, 0.3, 0.2);
    glPushMatrix();
    glTranslatef(0.07, 0, 0);
    glScalef(0.02, 2.6, 0.1);
    glutSolidCube(1);
    glPopMatrix();
    
    glPushMatrix();
    glTranslatef(0.07, 0, 0);
    glScalef(0.02, 0.1, 1.6);
    glutSolidCube(1);
    glPopMatrix();
    
    glPopMatrix();
}

void updateCamera() {
    float yawRad = cameraYaw * PI / 180.0f;
    float pitchRad = cameraPitch * PI / 180.0f;
    float forwardX = sin(yawRad) * cos(pitchRad);
    float forwardY = -sin(pitchRad);
    float forwardZ = -cos(yawRad) * cos(pitchRad);
    float rightX = sin(yawRad + PI/2);
    float rightZ = -cos(yawRad + PI/2);

    if (keys['w'] || keys['W']) {
        cameraPosX += forwardX * MOVE_SPEED;
        cameraPosY += forwardY * MOVE_SPEED;
        cameraPosZ += forwardZ * MOVE_SPEED;
    }
    if (keys['i'] || keys['I']) {
        cameraPosX -= forwardX * MOVE_SPEED;
        cameraPosY -= forwardY * MOVE_SPEED;
        cameraPosZ -= forwardZ * MOVE_SPEED;
    }
    if (keys['t'] || keys['T']) {
        cameraPosX -= rightX * MOVE_SPEED;
    }
    if (keys['h'] || keys['H']) {
        cameraPosX += rightX * MOVE_SPEED;
        cameraPosZ += rightZ * MOVE_SPEED;
    }
    if (keys[' ']) cameraPosY += MOVE_SPEED;
    if (keys[GLUT_KEY_CTRL_L] || keys[GLUT_KEY_CTRL_R]) cameraPosY -= MOVE_SPEED;
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(60.0, (double)windowWidth / windowHeight, 0.1, 100.0);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    float yawRad = cameraYaw * PI / 180.0f;
    float pitchRad = cameraPitch * PI / 180.0f;
    float lookX = cameraPosX + sin(yawRad) * cos(pitchRad);
    float lookY = cameraPosY - sin(pitchRad);
    float lookZ = cameraPosZ - cos(yawRad) * cos(pitchRad);

    gluLookAt(cameraPosX, cameraPosY, cameraPosZ, lookX, lookY, lookZ, 0.0f, 1.0f, 0.0f);
    
    updateLightingLogic(); 

    drawFloor();
	drawCarpet();
    drawWalls(); 
    drawAtap();
    drawCoverLamp();
    drawFloorLamp();
    drawCoverLamp2();
    drawFloorLamp2();
    drawChair();
    drawBookshelfCubes(1.2f, 1.4f, 0.8f);
    seat();
    rakBookLeft4();
    rakBookLeft3();
    rakBookRight4();
    rakBookRight3();
    plant();
    painting();
    window();

	glutSwapBuffers();
}

// ---------------------------------- Input Logic
void keyboard(unsigned char key, int x, int y) {
    keys[key] = true;

    switch (key) {

        case 27: // ESC
            exit(0);
            break;

        case 'l':
        case 'L':
            lightingEnabled = !lightingEnabled;
            break;

       case 'y':
        case 'Y':
            isDirectional = !isDirectional;
            break;

        // ===== SCALE RAK BUKU =====
        case '+':
        case '=':
            bookshelfScale += 0.1f;
            if (bookshelfScale > 1.7f)
                bookshelfScale = 1.7f;
            break;

        case '-':
            bookshelfScale -= 0.1f;
            if (bookshelfScale < 0.3f)
                bookshelfScale = 0.3f;
            break;
            
        // Rotasi Kursi
		case 'u': chairRotationY += 5.0f; break; // putar kiri
		case 'o': chairRotationY -= 5.0f; break; // putar kanan
    }
   
}

void keyboardUp(unsigned char key, int x, int y) {
     keys[key] = false;
}

void specialKey(int key, int x, int y) {
    if (key == GLUT_KEY_CTRL_L || key == GLUT_KEY_CTRL_R) {
        keys[key] = true;
    }
     // Kecepatan gerak
    float speed = 0.2f; 

    switch (key) {
        // MAJU (Ke arah Seat Belakang / Z Negatif)
        case GLUT_KEY_UP:    
            // Batas Belakang (Seat): Z tidak boleh lebih kecil dari -4.5
            // Kalau Z masih lebih besar dari -4.5, boleh mundur lagi
            if (chairPosZ > -4.5f) { 
                chairPosZ -= speed; 
            }
            break;
             // MUNDUR (Ke arah Depan Layar / Z Positif)
        case GLUT_KEY_DOWN:  
            // Batas Depan (Lantai): Z tidak boleh lebih besar dari 6.0
            if (chairPosZ < 6.0f) { 
                chairPosZ += speed; 
            }
            break;
            
        // KIRI (Ke arah Rak Buku / X Negatif)
        case GLUT_KEY_LEFT:  
            // Batas Kiri (Rak): X tidak boleh lebih kecil dari -3.5
            // (Rak ada di -6, kasih jarak buat badan kursi)
            if (chairPosX > -4.0f) { 
                chairPosX -= speed; 
            }
            break;
            
        // KANAN (Ke arah Dinding Kanan / X Positif)
        case GLUT_KEY_RIGHT: 
            // Batas Kanan (Dinding): X tidak boleh lebih besar dari 5.5
            // (Dinding ada di 7, kasih jarak buat badan kursi)
            if (chairPosX < 5.9f) { 
                chairPosX += speed; 
            }
            break;
    }
    
    glutPostRedisplay();
}

void specialKeyUp(int key, int x, int y) {
    if (key == GLUT_KEY_CTRL_L || key == GLUT_KEY_CTRL_R) {
        keys[key] = false;
    }
}

void mouseMotion(int x, int y) {
    int centerX = windowWidth / 2;
    int centerY = windowHeight / 2;
    if (x == centerX && y == centerY) return;
    float deltaX = (x - centerX) * MOUSE_SENSITIVITY * 50.0f;
    float deltaY = (y - centerY) * MOUSE_SENSITIVITY * 50.0f;
    cameraYaw += deltaX;
    cameraPitch += deltaY;
    if (cameraPitch > 89.0f) cameraPitch = 89.0f;
    if (cameraPitch < -89.0f) cameraPitch = -89.0f;
    glutWarpPointer(centerX, centerY);
}

void mouse(int button, int state, int x, int y) {
    if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN) {
        mouseActive = true;
        glutSetCursor(GLUT_CURSOR_NONE);
        glutWarpPointer(windowWidth/2, windowHeight/2);
        lastMouseX = windowWidth/2;
        lastMouseY = windowHeight/2;
    }
}

void idle() {
    updateCamera();
    glutPostRedisplay();
}

void reshape(int w, int h) {
    windowWidth = w;
    windowHeight = h;
    glViewport(0, 0, w, h);
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(windowWidth, windowHeight);
    glutCreateWindow("Reading Nook");
    glutFullScreen();

    glClearColor(0.1f, 0.1f, 0.15f, 1.0f);
    initLighting();

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);
    glutKeyboardUpFunc(keyboardUp);
    glutSpecialFunc(specialKey);
    glutSpecialUpFunc(specialKeyUp);
    glutPassiveMotionFunc(mouseMotion);
    glutMotionFunc(mouseMotion);
    glutMouseFunc(mouse);
    glutIdleFunc(idle);

    glutMainLoop();
    return 0;
}
