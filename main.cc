#include <iostream>
#include <random>
#include <SDL2/SDL.h>
#include <stdint.h>

#define FONT_WIDTH 24
#define FONT_HEIGHT 24
#define WIDTH 1000
#define HEIGHT 1000
#define CX 10
#define CY -10
#define MIDP 500

using namespace std;

typedef struct{
  float x,y;
} point;
typedef struct{
  point *p;
  uint32_t size;
} points;
typedef struct{
  int(*fx)(int);
  
} graph;
int gX, gY;
point p;
point p2;
point p3;
points ps;
bool init(), loop();
void kill();
inline void cartesian_plane();
inline float xCoordToGraph(float x);
inline float yCoordToGraph(float y);
inline float xGraphtoCoord(float x);
inline float yGraphtoCoord(float y);
inline float f(float x){
  return pow(x,2);
}
inline float f2(float x){
  return pow(x,2) + 10;
}
inline float f3(float x){
  return x+10;
}
inline float f4(float x){
  if(abs(x) > 30) return 30;
  return 30 * (sqrt(abs(x/30)) + sqrt(1-pow((x/30),2)));
  // return cos(x);
  // return 10;
  // return sqrt(abs(x)) + sqrt(1-pow(x,2));
}
inline float f5(float x){
  if(abs(x) > 30) return 30;

  return 30 * (sqrt(abs(x/30)) - sqrt(1-pow((x/30),2)));
}
SDL_Texture *load_font(SDL_Renderer *renderer);
SDL_Window *wind;
SDL_Renderer *renderer;
SDL_Surface *surf;

const unsigned char font_bitmap[FONT_HEIGHT][FONT_WIDTH] = {};

int main(int argc, char **argv){
  p.x = 10;
  p.y=10;

  p2.x = -10;
  p2.y = -10;

  p3.x = 10;
  p3.y = -10;
  ps.p = new point[4];
  ps.size = 4;

  ps.p[0].x = 10;
  ps.p[0].y = 10;

  ps.p[1].x = -10;
  ps.p[1].y = -10;

  ps.p[2].x = 10;
  ps.p[2].y = -10;

  ps.p[3].x = -10;
  ps.p[3].y = 10;
  
  
  
  // cout << C << "\n";
  cout << MIDP << "\n";
  // cout << p.x*C + MIDP << ", " << p.y*C+MIDP << "\n";
  if(!init()) return 1;
  while(loop()){
    SDL_Delay(10);
  }
  kill();

  return 0;
}
void kill(){
  SDL_DestroyRenderer(renderer);
  SDL_DestroyWindow(wind);
  SDL_Quit();
}

inline void drawPoint(point *p){
  SDL_RenderDrawPoint(renderer, xCoordToGraph(p->x), yCoordToGraph(p->y));
  
}
inline void drawLine(point *p1, point *p2){
  SDL_RenderDrawLine(renderer, xCoordToGraph(p1->x), yCoordToGraph(p1->y), xCoordToGraph(p2->x), yCoordToGraph(p2->y));
}
inline void interpolate(points *p){
  for(int i  = 0; i < p->size; i++){
    for(int j  = 0; j < p->size; j++){
      if(j != i){
        drawLine(&p->p[i], &p->p[j]);
      }
    }
    
  }
  
}
void plot_graph(float(*fx)(float)){
    static float startx = -(WIDTH/CX), endx = (WIDTH/CX);
  static point tmp = {0,0}, tmp2 = {0,0};
  static float step = 0.1;
  bool started = false;
  float y;
  for(float x = startx; x < endx;x+=step, y= fx(x)){
    if(started){
      tmp2 = {x,y};
      drawLine(&tmp, &tmp2);
      tmp = tmp2;
    }
    SDL_SetRenderDrawColor(renderer, 0, 0, 255, 255);    
    SDL_RenderDrawPoint(renderer, xCoordToGraph(x), yCoordToGraph(y));
    if(!started){
      started = true;
      tmp = {x,y};
    }
  }
  
  
}
inline void cartesian_plane(){

  SDL_RenderDrawLine(renderer, MIDP, 0, MIDP, HEIGHT);
  SDL_RenderDrawLine(renderer, 0, MIDP, WIDTH, MIDP);
}

bool loop(){
  static const uint8_t *keys = SDL_GetKeyboardState(NULL);
  SDL_Event e;
  SDL_Rect r;

  static int mx0 = -1, my0 = -1, my1 = -1, mx1 = -1;

  SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
  SDL_RenderClear(renderer);
  

  while(SDL_PollEvent(&e) != 0){
    switch(e.type){
      case SDL_QUIT:
        return false;
      case SDL_MOUSEBUTTONDOWN:
          mx0 = e.button.x;
          my0 = e.button.y;
        break;
      case SDL_MOUSEMOTION:
        mx1 = e.button.x;
        my1 = e.button.y;
        break;
      case SDL_MOUSEBUTTONUP:
        mx0 = my0 = mx1 = my1 = -1;
        break;
      default:break;
    }
  }
  SDL_SetRenderDrawColor(renderer, 255,255,255,255);
  cartesian_plane();
  // drawPoint(&p);
  // drawPoint(&p2);
  // drawPoint(&p3);
  plot_graph(f2);
  plot_graph(f3);
  // plot_graph(f4);
  // plot_graph(f5);
  SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
  // printf("p3: (%d,%d), p:(%d,%d)\n", xGraphtoCoord(p3.x),yGraphtoCoord(p3.y), p.x,p.y);
  // interpolate(&ps);
  if(keys[SDL_SCANCODE_1]){
    SDL_RenderDrawPoint(renderer, 10, 10);
  }
  if(keys[SDL_SCANCODE_2]){
    SDL_RenderDrawLine(renderer, 10,20,10,100);
    
  }
  if(keys[SDL_SCANCODE_3]){
    r.x = 20;
    r.y = 20;
    r.w = 100;
    r.h = 100;
    SDL_RenderFillRect(renderer, &r);
  }
  if(keys[SDL_SCANCODE_Q]){
    return false;
  }
  if ( mx0 != -1 ) {
		r.x = mx0;
		r.y = my0;
		r.w = mx1 - mx0;
		r.h = my1 - my0;
		SDL_RenderDrawRect( renderer, &r );
	}  SDL_RenderPresent(renderer);

  return true;
  
}
bool init(){
  if(SDL_Init(SDL_INIT_EVERYTHING) < 0){
    cout << "Error Initializing: " << SDL_GetError() << endl;
    return false;
  }

  wind = SDL_CreateWindow("Grapher", SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, WIDTH, HEIGHT, SDL_WINDOW_SHOWN);
  if(!wind){
    cout << "Error creating window: " << SDL_GetError() <<endl;
    return false;
    
  }

  renderer= SDL_CreateRenderer(wind, -1, SDL_RENDERER_ACCELERATED);
  if(!renderer){
    cout << "Error creating renderer: " << SDL_GetError() << endl;
    return false;
  }

  SDL_SetRenderDrawColor(renderer, 255,255,255,255);
  SDL_RenderClear(renderer);
  return true;
}
inline float xCoordToGraph(float x){
  return x*CX+MIDP;
}
inline float yCoordToGraph(float y){
  return y*CY+MIDP;
}
inline float xGraphtoCoord(float x){
  return (x-MIDP)/CX;
}
inline float yGraphtoCoord(float y){
  return (y-MIDP)/CY;
}
