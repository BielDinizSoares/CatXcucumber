#include "GameObject.h"

GameObject::GameObject(const char* path, float x_inicial, float y_inicial, float z_inicial, float s ) {
      if (!obj.load(path)) {
         std::cout << "Erro! " << path << std::endl;
      }
      x = x_inicial;
      y = y_inicial;
      z = z_inicial;
      escala = s;
   }

   void GameObject::draw() {
      glPushMatrix();
      glTranslatef(x, y, z);
      glRotatef(rotation + 180.0f, 0, 1, 0);
      glScalef(escala, escala, escala);
      obj.draw();
      glPopMatrix();
   }

void GameObject::mover(float step) {
   float rad = (rotation) * (3.14159f / 180.0f);
   x += step * sin(rad);
   z += step * cos(rad);
}





