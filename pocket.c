#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
asm(".global _start\n_start:\n mov r5,sp\n mov r3,#0\n sub sp,sp,#16\n str r3,[sp]\n str r3,[sp,#4]\n str r5,[sp,#8]\n ldr r0,=main\n ldr r1,[r5]\n add r2,r5,#4\n bl __uClibc_main\n .ltorg\n");
typedef struct{short x,y,w,h;} Rect;
typedef struct{int flags;void*fmt;int w,h;} Surf;
extern int SDL_Init(int),SDL_FillRect(Surf*,Rect*,unsigned),SDL_UpperBlit(Surf*,Rect*,Surf*,Rect*),SDL_PollEvent(void*),SDL_GetTicks(),TTF_Init();
extern void SDL_FreeSurface(Surf*),SDL_Quit(),SDL_Delay(int),SDL_Flip(Surf*),SDL_ShowCursor(int);
extern Surf *SDL_SetVideoMode(int,int,int,int),*TTF_RenderUTF8_Blended(void*,char*,unsigned);
extern void *TTF_OpenFont(char*,int);
extern unsigned SDL_MapRGB(void*,unsigned char,unsigned char,unsigned char);
Surf *screen;void *big,*small;
#define BG 0x10182c
#define FG 0xf6f7ff
#define GOLD 0xffce51
#define AQUA 0x57ebcb
void box(int x,int y,int w,int h,int c){
 Rect r={x,y,w,h};SDL_FillRect(screen,&r,SDL_MapRGB(screen->fmt,c>>16,c>>8,c));}
void label(char*t,int x,int y,int w,int c,int mini,int offset){
 Surf*s=TTF_RenderUTF8_Blended(mini?small:big,t,((c&255)<<16)|(c&65280)|(c>>16));if(!s)return;
 int m=s->w-w;if(m<0)m=0;if(!m)offset=0;else{while(offset>m+65)offset-=m+65;if(offset>m)offset=m;}
 Rect a={offset,0,w,s->h},b={x,y-s->h/2,0,0};SDL_UpperBlit(s,&a,screen,&b);SDL_FreeSurface(s);}
void star(int y,int c){int rows[]={16,16,56,511,254,124,108,198,130};
 for(int i=0;i<9;i++)for(int j=0;j<9;j++)if(rows[i]&(1<<j))box(9+2*j,y-9+i*2,2,2,c);}
char *id[]={"GB","GBC","GBA","NES","SNES","SMD","SMS","PCE","NEOGEO","MAME","PC",0};
char *name[]={"Game Boy","Game Boy Color","Game Boy Advance","Nintendo NES","Super Nintendo","Mega Drive","Master System","PC Engine","Neo Geo","Arcade","PC"};
char *emu[]={"gambatte/gambatte","gambatte/gambatte","gpsp_gameblabla/gpsp_gameblabla","fceux/fceux","snes9x4d/snes9x4d","picodrive/PicoDrive","smsplusgx/smsplusgx","temper/temper","gngeo/gngeo","mame4all/mame4all.dge","dosbox/dosbox"};
typedef struct{char path[512],title[300];int sys,fav;} Game;
Game games[3000];int count[16],n,list[3000],len,mode,pos,folder,sys,ask,err;
int compare(const void*a,const void*b){return strcasecmp(((Game*)a)->title,((Game*)b)->title);}
void load(){
 FILE*f=fopen("/tmp/pocket.list","r");char buf[512];if(!f)exit(1);
 while(n<3000&&fgets(buf,512,f)){buf[strcspn(buf,"\n")]=0;
 char*d=strchr(buf+10,'/');if(!d)continue;int i=0;
 for(;id[i];i++)if(strlen(id[i])==d-buf-10&&!strncmp(buf+10,id[i],d-buf-10))break;
 if(!id[i])continue;
 Game*g=games+n++;g->sys=i;count[i]++;strcpy(g->path,buf);
 strcpy(g->title,strrchr(buf,'/')+1);char*p=strrchr(g->title,'.');if(p)*p=0;
 p=strstr(g->title," (");if(p)*p=0;
 if(i==10)strcpy(g->title,strstr(buf,".wad")?"DOOM":"Commander Keen");
 }fclose(f);qsort(games,n,sizeof(Game),compare);
 f=fopen("stars.txt","r");if(f){while(fgets(buf,512,f)){buf[strcspn(buf,"\n")]=0;for(int i=0;i<n;i++)if(!strcmp(buf,games[i].path))games[i].fav=1;}fclose(f);}
 f=fopen("/tmp/pocket.state","r");if(f){fscanf(f,"%d%d%d%d",&mode,&pos,&sys,&folder);fclose(f);remove("/tmp/pocket.state");}}
void toggle(Game*g){FILE*f=fopen("stars.new","w");if(!f){err=1;return;}g->fav^=1;
 for(int i=0;i<n;i++)if(games[i].fav)fprintf(f,"%s\n",games[i].path);
 int bad=ferror(f);if(fclose(f)||bad||rename("stars.new","stars.txt")){err=1;g->fav^=1;}sync();}
void play(Game*g){
 char path[256],dir[256];int i=g->sys;
 snprintf(path,256,"/mnt/emus/%s",emu[i]);int doom=strstr(g->path,".wad")!=0;
 if(doom)strcpy(path,"/mnt/games/ccdoom/chocolate-doom");
 if(access(path,X_OK)){err=2;return;}
 FILE*f=fopen("/tmp/pocket.state","w");if(f){fprintf(f,"%d %d %d %d",mode,pos,sys,folder);fclose(f);}
 SDL_Quit();strcpy(dir,path);*strrchr(dir,'/')=0;if(chdir(dir))exit(42);
 int pid=fork();if(!pid){
 if(i==9)execl(path,path,g->title,"-rompath","/mnt/roms/MAME",NULL);
 else if(doom)execl(path,path,"-iwad",g->path,NULL);
 else if(i==10)execl(path,path,g->path,"-exit",NULL);
 else execl(path,path,g->path,NULL);
 _exit(1);}
 extern int waitpid(int,int*,int);if(pid>0)waitpid(pid,0,0);exit(42);}
void rebuild(){len=0;if(mode==1){for(int i=0;id[i];i++)if(count[i])list[len++]=i;}
 else for(int i=0;i<n;i++)if(mode?games[i].sys==sys:games[i].fav)list[len++]=i;
 if(pos>=len)pos=len-1;if(pos<0)pos=0;}
static int bars=-1;
static void sampleBattery(void){
 FILE *f=fopen("/sys/devices/platform/soc/1c23400.battery/power_supply/miyoo-battery/voltage_now","r");
 if(!f)f=fopen("/sys/class/power_supply/miyoo-battery/voltage_now","r");
 bars=-1;
 if(!f)return;
 char value[32];int mv=fgets(value,sizeof value,f)?atoi(value):0;
 fclose(f);
 if(mv>100000)mv/=1000;
 if(mv<2500||mv>4600)return;
 bars=mv<3240?0:mv<3500?1:mv<3750?2:mv<4000?3:4;
}
static void batteryIcon(void){
 int color=bars<0?FG:bars<=1?0xff646e:bars==2?GOLD:AQUA;
 box(279,10,33,18,color);box(281,12,29,14,BG);box(312,15,3,8,color);
 if(bars<0)label("?",291,19,14,FG,1,0);
 for(int i=0;i<bars;i++)box(283+i*7,14,5,10,color);
}
void draw(int shift){
 box(0,0,320,240,BG);char buf[32];star(19,GOLD);
 label(mode==0?"Favoriten":mode==1?"Alle Spiele":(sys==2?"GBA":name[sys]),34,19,171,AQUA,0,0);
 snprintf(buf,32,"%d/%d",len?pos+1:0,len);label(buf,209,19,68,FG,1,0);batteryIcon();
 int first=pos-2;if(first>len-5)first=len-5;if(first<0)first=0;
 for(int k=first;k<len&&k<first+5;k++){
 int y=54+(k-first)*33,active=k==pos,j=list[k],c=active?BG:FG;Game*g=games+j;
 int bg=active?AQUA:0x1e2a41;
 box(4,y-12,312,25,bg);box(7,y-15,306,31,bg);
 if(mode==1){label(name[j],13,y,237,c,0,0);snprintf(buf,32,"%d  >",count[j]);label(buf,259,y,55,c,1,0);}
 else{if(g->fav)star(y,active?0xffca00:GOLD);
 label(g->title,31,y,mode?277:217,c,0,active?shift:0);
 if(!mode)label(g->sys==8?"NEO":id[g->sys],252,y,62,active?BG:AQUA,1,0);}
 }
 if(!len){label("Noch keine Favoriten",28,85,290,FG,0,0);label("B   Alle Spiele öffnen",30,127,284,AQUA,0,0);label("X   Spiel merken",30,163,280,GOLD,0,0);}
 label(mode==1?"A  Öffnen":"A  Spielen",9,222,100,AQUA,1,0);
 label(!mode?"B  Alle Spiele":mode==1?"B  Favoriten":"B  Zurück",105,222,118,FG,1,0);
 if(mode!=1&&len)label(games[list[pos]].fav?"X  Entfernen":"X  Merken",213,222,107,GOLD,1,0);
 if(ask||err){box(10,66,300,108,AQUA);box(13,69,294,102,BG);
 label(err?(err==1?"Speicherfehler":"Emulator fehlt"):"Ausschalten?",32,100,260,FG,0,0);
 label(err?"B  Zurück":"A  Ja      B  Zurück",32,140,266,GOLD,0,0);}
 SDL_Flip(screen);}
int main(){
 load();if(SDL_Init(32)||TTF_Init())return 1;
 screen=SDL_SetVideoMode(320,240,16,0);SDL_ShowCursor(0);
 big=TTF_OpenFont("font.ttf",21);small=TTF_OpenFont("font.ttf",14);if(!screen||!big||!small)return 1;
 rebuild();int down[4]={0};int last=SDL_GetTicks(),paint=1,frame=0,battTime=-10000;
 for(;;){int ev[32],key=0,t=SDL_GetTicks();
 while(SDL_PollEvent(ev)){
  int type=ev[0]&255;
  // SDL 1.2: KEYDOWN = 2, KEYUP = 3
  if(type!=2 && type!=3)continue;
  int sym=ev[2];
  if(sym>=273 && sym<=276){
   int *pressed=&down[sym-273];
   if(type==3){*pressed=0;continue;}
   if(*pressed)continue;
   *pressed=1;
  }
  if(type==2){key=sym;break;}
 }
 if(key){last=t;paint=1;
 if(err)err=0;
 else if(ask){if(key==308){SDL_Quit();return 43;}if(key==306||key==13)ask=0;}
 else if(key==13)ask=1;
 else if(key==27){SDL_Quit();return 0;}
 else if(key==306){if(mode==2){mode=1;pos=folder;}else{mode=!mode;pos=0;}}
 else if(len){
 if(key==273)pos=pos?pos-1:len-1;
 if(key==274)pos=pos+1==len?0:pos+1;
 if(key==275)pos+=5;
 if(key==276)pos-=5;
 if(key==304&&mode!=1)toggle(&games[list[pos]]);
 if(key==308){if(mode==1){folder=pos;sys=list[pos];mode=2;pos=0;}else play(&games[list[pos]]);}
 }rebuild();}
 if(t-battTime>=10000){sampleBattery();battTime=t;paint=1;}
 if(paint||(mode!=1&&len&&t-last>800&&t-frame>=65)){draw(t-last<800?0:(t-last-800)>>5);paint=0;frame=t;}
 SDL_Delay(16);}
}
