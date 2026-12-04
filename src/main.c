#define _GNU_SOURCE
#define _POSIX_C_SOURCE 200809L
#include <dirent.h>
#include <errno.h>
#include <fcntl.h>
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
static char **files;
static size_t count, selected;
static const char *directory;
static char filter[128];
static char status[256];

static void restore(void) { tcsetattr(STDIN_FILENO, TCSAFLUSH, &saved); fputs("\033[?25h\033[?1049l", stdout); fflush(stdout); }
static int image(const char *name) { const char *dot = strrchr(name, '.'); return dot && (!strcasecmp(dot,".png") || !strcasecmp(dot,".jpg") || !strcasecmp(dot,".jpeg") || !strcasecmp(dot,".webp") || !strcasecmp(dot,".bmp") || !strcasecmp(dot,".gif")); }
static int compare(const void *a,const void *b) { return strcasecmp(*(char *const*)a, *(char *const*)b); }
static char *path_for(const char *name) { size_t n = strlen(directory)+strlen(name)+2; char *path=malloc(n); if(path) snprintf(path,n,"%s/%s",directory,name); return path; }
static void scan(void) {
 DIR *dir=opendir(directory); if(!dir){perror(directory);exit(1);} struct dirent *entry;
 while((entry=readdir(dir))) { if(!image(entry->d_name))continue; char *path=path_for(entry->d_name); struct stat st; int valid=path && !stat(path,&st)&&S_ISREG(st.st_mode);free(path);if(!valid)continue;char **next=realloc(files,(count+1)*sizeof(*files));if(!next){perror("realloc");exit(1);}files=next;files[count]=strdup(entry->d_name);if(!files[count])exit(1);count++; }
 closedir(dir);qsort(files,count,sizeof(*files),compare);
}
static int matches(size_t i) {return !*filter || strcasestr(files[i],filter)!=NULL;}
static size_t next_match(size_t from,int step) {if(!count)return 0;for(size_t n=0;n<count;n++){from=(from+count+step)%count;if(matches(from))return from;}return selected;}
static void preview(const char *path,int width,int height) {
 if(width<12||height<4)return;
 int pipefd[2];if(pipe(pipefd))return;pid_t pid=fork();if(pid==0){dup2(pipefd[1],1);dup2(open("/dev/null",0),2);close(pipefd[0]);close(pipefd[1]);char size[32];snprintf(size,sizeof(size),"%dx%d",width,height);execlp("chafa","chafa","--format=symbols","--size",size,path,(char*)NULL);_exit(127);}close(pipefd[1]);char buffer[4096];ssize_t n;while((n=read(pipefd[0],buffer,sizeof(buffer)))>0)fwrite(buffer,1,n,stdout);close(pipefd[0]);int result;waitpid(pid,&result,0);if(!WIFEXITED(result)||WEXITSTATUS(result))printf("\n  Install chafa for image previews.\n");
}
static void draw(void) {
 struct winsize ws={0};ioctl(1,TIOCGWINSZ,&ws);int rows=ws.ws_row?ws.ws_row:24,cols=ws.ws_col?ws.ws_col:80;
 printf("\033[H\033[2Jpossumwall  |  %s\n",directory);
 printf("j/k or arrows: browse   /: search   Enter: apply   q: quit\n");
 printf("Search: %s\n",filter);
 int shown=0;for(size_t i=0;i<count && shown<rows/3;i++)if(matches(i)){printf("%s %s\n",i==selected?">":" ",files[i]);shown++;}
 if(!shown)printf("No matching images.\n");
 if(count&&matches(selected)){char *path=path_for(files[selected]);printf("\n%s\n",path);fflush(stdout);preview(path,cols-2,rows-8-shown);free(path);}
 printf("\n%s\033[K",status);fflush(stdout);
}
static void apply(void) {if(!count || !matches(selected))return;char *path=path_for(files[selected]);restore();pid_t pid=fork();if(pid==0){execlp("opossumwm-wallpaper","opossumwm-wallpaper",path,(char*)NULL);_exit(127);}int result;waitpid(pid,&result,0);fprintf(stderr,"possumwall: %s\n",WIFEXITED(result)&&WEXITSTATUS(result)==0?"wallpaper applied":"apply failed; install opossumwm-wallpaper, swaybg and python-pywal");free(path);}
int main(int argc,char **argv) {
 if(argc!=2){fprintf(stderr,"Usage: possumwall IMAGE_DIRECTORY\n");return 2;}directory=argv[1];scan();if(!isatty(0)||!isatty(1)){fprintf(stderr,"possumwall needs a terminal\n");return 2;}if(tcgetattr(0,&saved))return 1;struct termios raw=saved;raw.c_lflag&=~(ICANON|ECHO);raw.c_cc[VMIN]=1;raw.c_cc[VTIME]=0;tcsetattr(0,TCSAFLUSH,&raw);atexit(restore);fputs("\033[?1049h\033[?25l",stdout);
 for(;;){draw();int ch=getchar();if(ch=='q'||ch==3)break;if(ch=='j'||ch=='\t')selected=next_match(selected,1);else if(ch=='k')selected=next_match(selected,-1);else if(ch==27){if(getchar()=='['){int arrow=getchar();if(arrow=='A')selected=next_match(selected,-1);if(arrow=='B')selected=next_match(selected,1);}}else if(ch=='/'){size_t len=0;filter[0]=0;for(;;){draw();int c=getchar();if(c=='\n'||c==27)break;if((c==127||c==8)&&len)filter[--len]=0;else if(c>=32&&c<127&&len<sizeof(filter)-1){filter[len++]=c;filter[len]=0;}}selected=next_match(count-1,1);}else if(ch=='\n'){apply();return 0;}}
 for(size_t i=0;i<count;i++) free(files[i]);
 free(files);return 0;
}
