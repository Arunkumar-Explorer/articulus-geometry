#include "MyCanvas.h"

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    MyCanvas* canvas = new MyCanvas();
    canvas->create(588, 644, canvas->title()); // Canvas owns the instance.
    glutMainLoop();
    return 0;
}
