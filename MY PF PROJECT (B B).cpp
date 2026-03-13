#include <iostream>
#include <graphics.h>


int ball_x, ball_y, ball_radius;
int rect_x, rect_y, rect_width, rect_height;
int score = 0;

int ball_direction_x = 1; // 1 for right, -1 for left
int ball_direction_y = 1; // 1 for down, -1 for up

void draw_ball()
{
    setcolor(WHITE);
    circle(ball_x, ball_y, ball_radius);
}

void draw_rect()
{
	setcolor(YELLOW);
    rectangle(rect_x, rect_y, rect_x+rect_width, rect_y+rect_height);
}

void move_ball()
{
    setcolor(WHITE);
    circle(ball_x, ball_y, ball_radius);
    
    // check for collision with walls
    if (ball_x+ball_radius >= getmaxx() || ball_x-ball_radius <= 0)
	{
        ball_direction_x *= -1;
    }
    if (ball_y+ball_radius >= getmaxy() || ball_y-ball_radius <= 0) 
	{
        ball_direction_y *= -1;
    }
    
    // move the ball in the current direction
    ball_x += ball_direction_x * 10;
    ball_y += ball_direction_y * 10;
    
    draw_ball();
}

	void move_rect(char direction) 
{
    setcolor(YELLOW);
    rectangle(rect_x, rect_y, rect_x+rect_width, rect_y+rect_height);
    if (direction == 'z' && rect_x > 0)
        rect_x -= 20;
    else if (direction == 'm' && rect_x+rect_width < getmaxx())
        rect_x += 20;
    draw_rect();
}

int check_collision() 
{
    if (ball_y+ball_radius >= rect_y && ball_y+ball_radius <= rect_y+rect_height && ball_x >= rect_x && ball_x <= rect_x+rect_width)
        return 1;
    else
        return 0;
}
void update_score() 
{
    score++;
    setcolor(WHITE);
    outtextxy(10, 10, "Score:");
    char str[10];
    sprintf(str, "%d", score);
    outtextxy(60, 10, str);
}

int main() 
{
    initwindow(800, 600, "Bouncing Ball Game");

    ball_x = 400;
    ball_y = 300;
    ball_radius = 20;

    rect_x = 400;
    rect_y = 500;
    rect_width = 120;
    rect_height = 20;

    draw_ball();
    draw_rect();

    while (ball_y < getmaxy()) 
	{
        move_ball();
        if (kbhit()) 
		{
            char ch = getch();
            move_rect(ch);
        }
        if (check_collision()) 
		{
            ball_y -= 100;
            update_score();
        }
        if(ball_y == 580 )
        {
        	break;
		}
        cleardevice();
        draw_ball();
        draw_rect();
        delay(50);
    }

   setcolor(GREEN);
	outtextxy(350, 250, "GAME OVER");

// print the final score
	char score_str[20];
	sprintf(score_str, "Final score: %d", score);
	outtextxy(330, 280, score_str);

	getch();
	closegraph();

return 0;

}
    
    
	
