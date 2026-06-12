#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600

typedef struct {
    int x, y;
} Point;

// Функция для вычисления точки на кривой Безье по параметру t (0..1)
Point bezier(Point p0, Point p1, Point p2, Point p3, double t) {
    double u = 1 - t;
    double tt = t * t;
    double uu = u * u;
    double uuu = uu * u;
    double ttt = tt * t;

    int x = (int)(uuu * p0.x + 3 * uu * t * p1.x + 3 * u * tt * p2.x + ttt * p3.x);
    int y = (int)(uuu * p0.y + 3 * uu * t * p1.y + 3 * u * tt * p2.y + ttt * p3.y);
    
    Point result = {x, y};
    return result;
}

// Функция для рисования пикселя (ставим цвет)
void put_pixel(unsigned char *img, int x, int y, int r, int g, int b) {
    if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
        int pos = (y * WIDTH + x) * 3;
        img[pos] = r;
        img[pos+1] = g;
        img[pos+2] = b;
    }
}

// Рисуем линию между двумя точками (алгоритм Брезенхема)
void draw_line(unsigned char *img, Point p1, Point p2, int r, int g, int b) {
    int x1 = p1.x, y1 = p1.y;
    int x2 = p2.x, y2 = p2.y;
    
    int dx = abs(x2 - x1);
    int dy = abs(y2 - y1);
    int sx = (x1 < x2) ? 1 : -1;
    int sy = (y1 < y2) ? 1 : -1;
    int err = dx - dy;
    
    while (1) {
        put_pixel(img, x1, y1, r, g, b);
        if (x1 == x2 && y1 == y2) break;
        int e2 = 2 * err;
        if (e2 > -dy) { err -= dy; x1 += sx; }
        if (e2 < dx) { err += dx; y1 += sy; }
    }
}

int main() {
    // 1. Выделяем память под изображение (RGB)
    unsigned char *image = (unsigned char*)malloc(WIDTH * HEIGHT * 3);
    if (!image) return 1;
    
    // 2. Заливаем фон белым
    for (int i = 0; i < WIDTH * HEIGHT; i++) {
        image[i*3] = 255;     // R
        image[i*3+1] = 255;   // G
        image[i*3+2] = 255;   // B
    }
    
    // 3. Задаём контрольные точки кривой Безье (можно менять)
    Point p0 = {100, 500};
    Point p1 = {200, 100};
    Point p2 = {600, 100};
    Point p3 = {700, 500};
    
    // 4. Рисуем вспомогательные линии (серым)
    draw_line(image, p0, p1, 200, 200, 200);
    draw_line(image, p1, p2, 200, 200, 200);
    draw_line(image, p2, p3, 200, 200, 200);
    
    // 5. Рисуем контрольные точки (красным, размером 5x5)
    for (int dy = -2; dy <= 2; dy++) {
        for (int dx = -2; dx <= 2; dx++) {
            put_pixel(image, p0.x + dx, p0.y + dy, 255, 0, 0);
            put_pixel(image, p1.x + dx, p1.y + dy, 255, 0, 0);
            put_pixel(image, p2.x + dx, p2.y + dy, 255, 0, 0);
            put_pixel(image, p3.x + dx, p3.y + dy, 255, 0, 0);
        }
    }
    
    // 6. Рисуем саму кривую Безье (синим)
    for (double t = 0; t <= 1; t += 0.005) {
        Point pt = bezier(p0, p1, p2, p3, t);
        put_pixel(image, pt.x, pt.y, 0, 0, 255);
    }
    
    // 7. Записываем результат в PPM файл
    FILE *f = fopen("bezier.ppm", "wb");
    if (!f) return 1;
    fprintf(f, "P6\n%d %d\n255\n", WIDTH, HEIGHT);
    fwrite(image, 1, WIDTH * HEIGHT * 3, f);
    fclose(f);
    
    free(image);
    
    printf("Изображение сохранено в bezier.ppm\n");
    return 0;
}