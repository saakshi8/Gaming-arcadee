#include "splashkit.h"
#include <vector>
#include <iostream>
using namespace std;
void set_up_window()
{
    open_window("Gaming arcade", 800,600);
}
struct fruit
{
    double x;
    double y;
    bool active;
};
struct basket_details
{
    double x;
    double y;
    bitmap image;
};
void load_bitmap_fruit_catch(basket_details &Basket, bitmap &fruit_image)
{
       Basket.image= load_bitmap("basket","Basket_img.png");
       fruit_image=load_bitmap("watermelon","Watermelon_img.png");

}
void setup_fruit_catch(fruit fruits[], basket_details &basket)
{
    basket.x =350;
    basket.y =520;
    for(int i=0;i<10;i++)
    {
        fruits[i].x = rnd(800);
        fruits[i].y = rnd(600);
        fruits[i].active = true;
    }
}
void move_basket(basket_details &basket)
{
    if(key_down(RIGHT_KEY))
    {
        basket.x += 3;
    }
    else if (key_down(LEFT_KEY))
    {
        basket.x -= 3;
    }
    else if (key_down(UP_KEY))
    {
        basket.y -=3;
    }
    else if (key_down(DOWN_KEY))
    {
        basket.y +=3;
    }
}
bool check_collision(double fx, double fy, basket_details &basket)
{
    double bw= bitmap_width(basket.image);
    double bh = bitmap_height(basket.image);
   return ((fx < basket.x + bw) && (fy < basket.y + bh));
}
void update_fruits(fruit fruits[],int size,basket_details &basket,int score)
{
  for(int i=0;i<size;i++)
  {
    if(!fruits[i].active)
    continue;
    fruits[i].y+=3;
    if(check_collision(fruits[i].x, fruits[i].y, basket))
    {
      score++;
    }
    fruits[i].x= rnd(800);
    fruits[i].y=-50;
  
    if(fruits[i].y>600)
    {
      fruits[i].x =rnd(750);
      fruits[i].y = -50;
    }
}
}

void draw_fruit_catch(fruit fruits[],int size , basket_details basket, bitmap fruit_image,int &score)
{
    clear_screen(color_black());
    for(int i=0;i<size;i++)
    {
        if(fruits[i].active)
        {
            draw_bitmap(fruit_image,fruits[i].x,fruits[i].y);
            
        }
    }
    draw_bitmap(basket.image,basket.x,basket.y);
    draw_text("Score: " + to_string(score), color_white(), 10, 10);
    refresh_screen(60);
}    
void play_fruit_catch()
{
  const int num_fruits =10;
  fruit fruits[num_fruits];
  basket_details basket;
  bitmap fruit_image;
  load_bitmap_fruit_catch(basket,fruit_image);
  setup_fruit_catch(fruits,basket);
  int score=0;
  while(!quit_requested())
  {
    process_events();
    move_basket(basket);
    update_fruits(fruits,num_fruits,basket,score);
    draw_fruit_catch(fruits,num_fruits,basket,fruit_image,score);
  }
  
}
void play_mind_maze()
{

}

int main()
{
    set_up_window();
    play_fruit_catch();


    return 0;
}