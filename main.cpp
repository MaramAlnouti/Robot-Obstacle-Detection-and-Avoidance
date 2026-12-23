#include <graphics.h>
#include <stdio.h>
#include <conio.h>

const int WIDTH = 1000;
const int HEIGHT = 560;
const int TOTAL = 10;
const int ROBOT_X = 150;
const int LANE1 = 430;
const int LANE2 = 475;

int scrollX = 0;
int robotY = LANE1;
int eyeColor = GREEN;
int nextObstacle = 0;
int avoided = 0;
int running = 1;
int state = 0;
int page = 0;
int obstacleRight = 0;

char message[100];

void filledCircle(int x, int y, int r, int color, int border = BLACK)
{
    setcolor(border);
    setfillstyle(SOLID_FILL, color);
    circle(x, y, r);
    floodfill(x, y, border);
}

void filledRectangle(int x1, int y1, int x2, int y2, int color)
{
    setcolor(BLACK);
    setfillstyle(SOLID_FILL, color);
    rectangle(x1, y1, x2, y2);
    floodfill((x1 + x2) / 2, (y1 + y2) / 2, BLACK);
}

void drawBackground()
{
    setfillstyle(SOLID_FILL, COLOR(30, 110, 200));
    bar(0, 0, WIDTH, 300);

    setfillstyle(SOLID_FILL, COLOR(40, 150, 40));
    bar(0, 300, WIDTH, HEIGHT);

    setfillstyle(SOLID_FILL, COLOR(60, 60, 65));
    bar(0, 340, WIDTH, 490);

    setcolor(WHITE);
    line(0, 340, WIDTH, 340);
    line(0, 490, WIDTH, 490);

    for (int x = -(scrollX % 40); x < WIDTH; x += 40)
    {
        line(x, 430, x + 25, 430);
        line(x, 475, x + 25, 475);
    }

    setcolor(YELLOW);
    line(845, 70, 860, 70);
    line(940, 70, 955, 70);
    line(900, 15, 900, 30);
    line(900, 110, 900, 125);
    line(860, 30, 870, 40);
    line(930, 40, 940, 30);
    line(860, 110, 870, 100);
    line(930, 100, 940, 110);

    filledCircle(900, 70, 30, YELLOW, YELLOW);

    for (int i = 0; i < 20; i++)
    {
        int x = 150 + 400 * i - scrollX / 3;
        int y = 60 + (i % 3) * 25;

        if (x > 0 && x < 900)
        {
            filledCircle(x, y, 20, WHITE, WHITE);
            filledCircle(x + 28, y - 15, 25, WHITE, WHITE);
            filledCircle(x + 58, y, 20, WHITE, WHITE);

            setfillstyle(SOLID_FILL, WHITE);
            bar(x, y, x + 58, y + 20);
        }
    }

    for (int i = 0; i < 40; i++)
    {
        int x = 100 + 250 * i - scrollX;

        if (x > 0 && x < WIDTH)
        {
            filledRectangle(x - 6, 304, x + 6, 338,
                            COLOR(110, 60, 20));

            filledCircle(x, 276, 28,
                         COLOR(20, 110, 30));
        }
    }

    for (int i = 0; i < 25; i++)
    {
        int x = 300 + 400 * i - scrollX;

        if (x > 0 && x < WIDTH)
        {
            filledRectangle(x - 6, 514, x + 6, 548,
                            COLOR(110, 60, 20));

            filledCircle(x, 486, 28,
                         COLOR(20, 110, 30));
        }
    }
}

int obstacleLeft(int n)
{
    return 600 + 450 * n;
}

int obstacleWidth(int n)
{
    if (n % 2 == 0)
        return 50;

    return 65;
}

void drawObstacles()
{
    for (int n = 0; n < TOTAL; n++)
    {
        int x = obstacleLeft(n) - scrollX;

        if (x <= -70 || x >= WIDTH)
            continue;

        if (n % 2 == 0)
        {
            filledRectangle(x, 380, x + 50, 430,
                            COLOR(190, 100, 20));

            setcolor(BLACK);
            line(x, 380, x + 50, 430);
            line(x + 50, 380, x, 430);
            rectangle(x + 5, 385, x + 45, 425);
        }
        else
        {
            setcolor(BLACK);
            moveto(x, 430);
            lineto(x + 10, 375);
            lineto(x + 25, 345);
            lineto(x + 42, 345);
            lineto(x + 57, 375);
            lineto(x + 65, 430);
            lineto(x, 430);

            setfillstyle(SOLID_FILL, COLOR(100, 105, 115));
            floodfill(x + 32, 390, BLACK);

            line(x + 25, 360, x + 32, 385);
            line(x + 32, 385, x + 22, 405);
        }
    }
}

void drawRobot()
{
    int x = ROBOT_X;
    int y = robotY;

    filledRectangle(x - 13, y - 25, x - 5, y - 6,
                    COLOR(150, 150, 155));

    filledRectangle(x + 5, y - 25, x + 13, y - 6,
                    COLOR(150, 150, 155));

    setfillstyle(SOLID_FILL, BLACK);
    bar(x - 18, y - 6, x - 4, y);
    bar(x + 4, y - 6, x + 18, y);

    filledRectangle(x - 22, y - 62, x + 22, y - 25,
                    COLOR(20, 70, 200));

    filledRectangle(x - 10, y - 52, x + 10, y - 42,
                    COLOR(120, 220, 255));

    setcolor(COLOR(150, 150, 155));
    setlinestyle(SOLID_LINE, 0, THICK_WIDTH);

    line(x - 22, y - 56, x - 34, y - 32);
    line(x + 22, y - 56, x + 34, y - 32);

    setlinestyle(SOLID_LINE, 0, NORM_WIDTH);

    filledCircle(x - 35, y - 29, 4,
                 COLOR(150, 150, 155));

    filledCircle(x + 35, y - 29, 4,
                 COLOR(150, 150, 155));

    setcolor(BLACK);
    line(x, y - 66, x, y - 62);

    filledRectangle(x - 18, y - 96, x + 18, y - 66,
                    COLOR(150, 150, 155));

    filledCircle(x - 9, y - 81, 5, eyeColor);
    filledCircle(x + 9, y - 81, 5, eyeColor);

    setcolor(BLACK);
    line(x, y - 96, x, y - 104);

    filledCircle(x, y - 108, 4, RED);
}

void drawText()
{
    settextstyle(DEFAULT_FONT, HORIZ_DIR, 1);

    setfillstyle(SOLID_FILL, BLACK);
    bar(10, 5, 250, 25);

    setbkcolor(BLACK);
    setcolor(WHITE);

    sprintf(message, "Obstacles avoided: %d / %d",
            avoided, TOTAL);

    outtextxy(18, 10, message);

    setbkcolor(COLOR(40, 150, 40));

    outtextxy(20, 520,
              "Robot Obstacle Detection and Avoidance");

    outtextxy(20, 538,
              "Advanced Implementation - Press Q to quit");

    if (state == 1 || state == 8)
    {
        int color;

        if (state == 1)
            color = COLOR(180, 0, 0);
        else
            color = COLOR(0, 120, 0);

        setfillstyle(SOLID_FILL, color);
        bar(60, 30, 840, 66);

        setbkcolor(color);
        setcolor(WHITE);
        settextstyle(DEFAULT_FONT, HORIZ_DIR, 2);

        if (state == 1)
        {
            outtextxy(66, 40,
                      "Obstacle Detected! Press J to Jump or D to Dodge");
        }
        else
        {
            outtextxy(66, 40,
                      "End of the road reached. Press any key to exit.");
        }
    }
}

void drawScene()
{
    setactivepage(page);

    drawBackground();
    drawObstacles();
    drawRobot();
    drawText();

    setvisualpage(page);

    page = 1 - page;

    delay(20);
}

void finishObstacle()
{
    eyeColor = GREEN;
    avoided++;
    nextObstacle++;
    state = 0;
}

void updateMovement()
{
    if (state == 0)
    {
        if (nextObstacle >= TOTAL)
        {
            if (scrollX >= obstacleLeft(TOTAL - 1) + 450)
                state = 8;
            else
                scrollX += 3;

            return;
        }

        int left = obstacleLeft(nextObstacle);

        if (left - scrollX <= ROBOT_X + 140)
        {
            obstacleRight = left + obstacleWidth(nextObstacle);
            eyeColor = RED;
            state = 1;
        }
        else
        {
            scrollX += 3;
        }
    }
    else if (state == 1)
    {
        char key = getch();

        if (key == 'j' || key == 'J')
            state = 2;
        else if (key == 'd' || key == 'D')
            state = 5;
        else if (key == 'q' || key == 'Q')
            running = 0;
    }
    else if (state == 2)
    {
        robotY -= 5;
        scrollX += 2;

        if (robotY <= LANE1 - 120)
            state = 3;
    }
    else if (state == 3)
    {
        scrollX += 5;

        if (obstacleRight - scrollX + 10 <= ROBOT_X - 40)
            state = 4;
    }
    else if (state == 4)
    {
        robotY += 5;
        scrollX += 2;

        if (robotY >= LANE1)
        {
            robotY = LANE1;
            finishObstacle();
        }
    }
    else if (state == 5)
    {
        robotY += 5;
        scrollX += 4;

        if (robotY >= LANE2)
            state = 6;
    }
    else if (state == 6)
    {
        scrollX += 4;

        if (obstacleRight - scrollX + 10 <= ROBOT_X - 40)
            state = 7;
    }
    else if (state == 7)
    {
        robotY -= 5;
        scrollX += 4;

        if (robotY <= LANE1)
        {
            robotY = LANE1;
            finishObstacle();
        }
    }
    else if (state == 8)
    {
        getch();
        running = 0;
    }
}

int main()
{
    initwindow(WIDTH, HEIGHT,
               "Robot Obstacle Detection and Avoidance");

    while (running)
    {
        if (state != 1 && state != 8 && kbhit())
        {
            char key = getch();

            if (key == 'q' || key == 'Q')
                running = 0;
        }

        if (!running)
            break;

        drawScene();
        updateMovement();
    }

    closegraph();
    return 0;
}
