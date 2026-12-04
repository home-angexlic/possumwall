#define _GNU_SOURCE
#define _POSIX_C_SOURCE 200809L
#include <dirent.h>
#include <errno.h>
#include <time.h>
#include <fcntl.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <sys/ioctl.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <termios.h>
#include <unistd.h>

static struct termios saved;
static int screen_active;
static char **files;
static size_t count, selected;
static char *directory;
static char filter[128];
static char status[256];

static void restore(void) {
 if (!screen_active) return;
 screen_active=0;
 fputs("\033_Ga=d\033\\\033[0m\033[2J\033[H\033[?25h\033[?1049l",stdout);
 fflush(stdout);
 tcsetattr(STDIN_FILENO,TCSAFLUSH,&saved);
}
static void interrupted(int signo) { restore(); _exit(128+signo); }
static int image(const char *name) { const char *dot = strrchr(name, '.'); return dot && (!strcasecmp(dot,".png") || !strcasecmp(dot,".jpg") || !strcasecmp(dot,".jpeg") || !strcasecmp(dot,".webp") || !strcasecmp(dot,".bmp") || !strcasecmp(dot,".gif")); }
static int compare(const void *a,const void *b) { return strcasecmp(*(char *const*)a, *(char *const*)b); }
static char *path_for(const char *name) { size_t n = strlen(directory)+strlen(name)+2; char *path=malloc(n); if(path) snprintf(path,n,"%s/%s",directory,name); return path; }
static void scan(void) {
 for(size_t i=0;i<count;i++) free(files[i]);
 free(files);files=NULL;count=selected=0;
 DIR *dir=opendir(directory); if(!dir){perror(directory);exit(1);} struct dirent *entry;
 while((entry=readdir(dir))) { if(!image(entry->d_name))continue; char *path=path_for(entry->d_name); struct stat st; int valid=path && !stat(path,&st)&&S_ISREG(st.st_mode);free(path);if(!valid)continue;char **next=realloc(files,(count+1)*sizeof(*files));if(!next){perror("realloc");exit(1);}files=next;files[count]=strdup(entry->d_name);if(!files[count])exit(1);count++; }
 closedir(dir);qsort(files,count,sizeof(*files),compare);
}
static int matches(size_t i) {return !*filter || strcasestr(files[i],filter)!=NULL;}
static size_t next_match(size_t from,int step) {if(!count)return 0;for(size_t n=0;n<count;n++){from=(from+count+step)%count;if(matches(from))return from;}return selected;}
static int kitty_terminal(void) {
 const char *term=getenv("TERM");
 return getenv("KITTY_WINDOW_ID")!=NULL || (term && strstr(term,"kitty"));
}
static int preview_native_kitty(const char *path,int width,int height,int x) {
 char place[80];
 snprintf(place,sizeof(place),"%dx%d@%dx5",width,height,x-1);
 for(int backend=0;backend<2;backend++){
  pid_t pid=fork();
  if(pid<0)return 0;
  if(pid==0){
   int null=open("/dev/null",O_WRONLY);
   if(null>=0){dup2(null,STDERR_FILENO);close(null);}
   if(backend==0){
    execlp("kitten","kitten","icat","--stdin=no","--transfer-mode=stream",
           "--place",place,"--align=center","--scale-up=no","--loop=0",path,(char*)NULL);
   }else{
    execlp("kitty","kitty","+kitten","icat","--stdin=no","--transfer-mode=stream",
           "--place",place,"--align=center","--scale-up=no","--loop=0",path,(char*)NULL);
   }
   _exit(127);
  }
  int result=0;
  if(waitpid(pid,&result,0)<0)return 0;
  if(WIFEXITED(result)&&WEXITSTATUS(result)==0)return 1;
 }
 return 0;
}
static int preview_chafa(const char *path,int width,int height,int x,const char *format) {
 int pipefd[2];if(pipe(pipefd))return 0;
 pid_t pid=fork();
 if(pid<0){close(pipefd[0]);close(pipefd[1]);return 0;}
 if(pid==0){
  if(dup2(pipefd[1],STDOUT_FILENO)<0)_exit(127);
  int null=open("/dev/null",O_WRONLY);
  if(null>=0){dup2(null,STDERR_FILENO);close(null);}
  close(pipefd[0]);close(pipefd[1]);
  char size[32];
  snprintf(size,sizeof(size),"%dx%d",width,height);
  if(!strcmp(format,"symbols")){
   execlp("chafa","chafa","--format=symbols","--symbols=block,quad,half,braille",
          "--colors=full","--size",size,"--view-size",size,"--animate=off",path,(char*)NULL);
  }else if(!strcmp(format,"kitty")){
   execlp("chafa","chafa","--format=kitty","--size",size,
          "--view-size",size,"--animate=off",path,(char*)NULL);
  }else{
   execlp("chafa","chafa","--format=sixels","--size",size,
          "--view-size",size,"--animate=off",path,(char*)NULL);
  }
  _exit(127);
 }
 close(pipefd[1]);
 printf("\033[6;%dH",x);
 char buffer[4096];ssize_t n;
 int row=6,is_symbols=!strcmp(format,"symbols");
 while((n=read(pipefd[0],buffer,sizeof(buffer)))>0){
  for(ssize_t i=0;i<n;i++){
   if(is_symbols&&buffer[i]=='\n'){
    if(++row>height+5)continue;
    printf("\033[%d;%dH",row,x);
   }else if(!is_symbols||row<=height+5)putchar(buffer[i]);
  }
 }
 close(pipefd[0]);
 int result=0;
 if(waitpid(pid,&result,0)<0)return 0;
 return WIFEXITED(result)&&WEXITSTATUS(result)==0;
}
static void preview(const char *path,int width,int height,int x) {
 if(width<12||height<4)return;
 const char *term=getenv("TERM");
 const char *program=getenv("TERM_PROGRAM");
 int kitty=kitty_terminal();
 int ghostty=(term&&strstr(term,"ghostty"))||
            (program&&!strcasecmp(program,"ghostty"))||
            getenv("GHOSTTY_RESOURCES_DIR")!=NULL;
 int foot=term&&strstr(term,"foot");
 int multiplexer=getenv("TMUX")!=NULL||getenv("STY")!=NULL;
 if(kitty&&!multiplexer&&preview_native_kitty(path,width,height,x)){
  snprintf(status,sizeof(status),"Preview: Kitty native image (full resolution)");
  return;
 }
 if((kitty||ghostty)&&!multiplexer&&preview_chafa(path,width,height,x,"kitty")){
  snprintf(status,sizeof(status),"Preview: Kitty graphics protocol");
  return;
 }
 if(foot&&!multiplexer&&preview_chafa(path,width,height,x,"sixels")){
  snprintf(status,sizeof(status),"Preview: SIXEL image graphics");
  return;
 }
 if(preview_chafa(path,width,height,x,"symbols")){
  snprintf(status,sizeof(status),"Preview: character art (limited detail; use Kitty or Ghostty)");
  return;
 }
 snprintf(status,sizeof(status),"Preview unavailable: install chafa");
}
static void draw(void) {
 struct winsize ws={0};ioctl(1,TIOCGWINSZ,&ws);
 int rows=ws.ws_row?ws.ws_row:24,cols=ws.ws_col?ws.ws_col:80;
 int left=cols/3;if(left>40)left=40;if(left<22)left=22;
 printf("\033_Ga=d\033\\\033[H\033[2J\033[1;1H\033[1m ◈ POSSUMWALL \033[0m  %s",directory);
 printf("\033[2;1H\033[2m Browse wallpapers  •  Enter applies image\033[0m");
 printf("\033[4;1H\033[1m  ▦ WALLPAPERS\033[0m");
 printf("\033[4;%dH\033[1m ◩ PREVIEW\033[0m",left+3);
 for(int row=4;row<rows-2;row++)printf("\033[%d;%dH\033[2m│\033[0m",row,left);
 size_t start=selected>=(size_t)(rows-7)?selected-(size_t)(rows-8):0;
 for(int row=0;row<rows-8;row++){
  size_t i=start+(size_t)row;
  if(i>=count)break;
  printf("\033[%d;2H",row+6);
  if(i==selected)printf("\033[7m %-*.*s \033[0m",left-4,left-4,files[i]);
  else printf(" %-*.*s ",left-4,left-4,files[i]);
 }
 if(!count)printf("\033[6;2HNo images in this folder");
 if(count&&matches(selected)){
  char *path=path_for(files[selected]);
  printf("\033[5;%dH\033[2m%.*s\033[0m",left+3,cols-left-5,files[selected]);
  fflush(stdout);preview(path,cols-left-5,rows-9,left+3);free(path);
 }
 printf("\033[%d;1H\033[2m────────────────────────────────────────────────────────────\033[0m",rows-2);
 printf("\033[%d;2Hj/k move   / search   r random   Enter apply   q quit",rows-1);
 printf("\033[%d;2HSearch: %s  %s\033[K",rows,filter,status);
 fflush(stdout);
}
static void apply(void) {
 if (!count || !matches(selected)) return;
 char *path=path_for(files[selected]);
 if (!path) { perror("malloc"); return; }
 restore();
 pid_t pid=fork();
 if (pid==0) { execlp("opossumwm-wallpaper","opossumwm-wallpaper",path,(char*)NULL); _exit(127); }
 int result=0;
 if (pid<0 || waitpid(pid,&result,0)<0) { perror("possumwall"); free(path); return; }
 fprintf(stderr,"possumwall: %s\n",WIFEXITED(result)&&WEXITSTATUS(result)==0?"wallpaper applied":"apply failed; run opossumwm-wallpaper IMAGE for the exact error");
 free(path);
}
int main(int argc,char **argv) {
 if(argc>2){fprintf(stderr,"Usage: possumwall [IMAGE_DIRECTORY]\n");return 2;}const char *home=getenv("HOME");if(argc==2)directory=strdup(argv[1]);else if(home){size_t n=strlen(home)+16;directory=malloc(n);snprintf(directory,n,"%s/Pictures",home);}else directory=strdup(".");scan();if(!isatty(0)||!isatty(1)){fprintf(stderr,"possumwall needs a terminal\n");return 2;}if(tcgetattr(0,&saved))return 1;struct termios raw=saved;raw.c_lflag&=~(ICANON|ECHO);raw.c_cc[VMIN]=1;raw.c_cc[VTIME]=0;tcsetattr(0,TCSAFLUSH,&raw);atexit(restore);signal(SIGINT,interrupted);signal(SIGTERM,interrupted);signal(SIGHUP,interrupted);screen_active=1;fputs("\033[?1049h\033[?25l",stdout);
 for(;;){draw();int ch=getchar();if(ch=='q'||ch==3)break;if(ch=='r'&&count){srand((unsigned)time(NULL));selected=(size_t)rand()%count;continue;}if(ch=='j'||ch=='\t')selected=next_match(selected,1);else if(ch=='k')selected=next_match(selected,-1);else if(ch==27){if(getchar()=='['){int arrow=getchar();if(arrow=='A')selected=next_match(selected,-1);if(arrow=='B')selected=next_match(selected,1);}}else if(ch=='/'){size_t len=0;filter[0]=0;for(;;){draw();int c=getchar();if(c=='\n'||c==27)break;if((c==127||c==8)&&len)filter[--len]=0;else if(c>=32&&c<127&&len<sizeof(filter)-1){filter[len++]=c;filter[len]=0;}}selected=next_match(count-1,1);}else if(ch=='\n'){apply();return 0;}}
 for(size_t i=0;i<count;i++) free(files[i]);
 free(files);free(directory);return 0;
}
