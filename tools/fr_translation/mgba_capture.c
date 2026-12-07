/*
 * mgba_capture : pilote mGBA sans fenêtre pour les tests visuels de la traduction.
 *
 * Compilation (Ubuntu/Debian : apt install libmgba-dev) :
 *     gcc -O2 tools/fr_translation/mgba_capture.c -o mgba_capture -lmgba
 * Usage :
 *     ./mgba_capture pokeemerald_modern.gba scenario.txt [sauvegarde.sav] > /dev/null
 *
 * Le scénario est une suite de commandes, une par ligne :
 *     wait N              attendre N images sans touche
 *     press TOUCHE N      appuyer N images puis relâcher (+6 images) ; TOUCHE = A, B, START,
 *                         SELECT, UP, DOWN, LEFT, RIGHT, L, R, ou combinaison A+B
 *     hold TOUCHE N       maintenir N images sans relâcher (ex. hold R 5 puis hold R+START 3)
 *     shot fichier.ppm    capture d'écran 240x160 (PPM, convertible en PNG avec Pillow)
 *     savestate f.ss      sauvegarde d'état ; loadstate f.ss pour la recharger
 * Un état sauvegardé n'est valable que pour la ROM exacte qui l'a produit.
 */
#include <mgba/core/core.h>
#include <mgba/core/config.h>
#include <mgba/core/serialize.h>
#include <mgba-util/vfs.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
static int keymap1(const char*k);
static int keymap(const char*k){char b[64];strcpy(b,k);int r=0;for(char*t=strtok(b,"+");t;t=strtok(NULL,"+"))r|=keymap1(t);return r;}
static int keymap1(const char*k){const char*n[]={"A","B","SELECT","START","RIGHT","LEFT","UP","DOWN","R","L"};for(int i=0;i<10;i++)if(!strcmp(k,n[i]))return 1<<i;return 0;}
int main(int argc,char**argv){
  struct mCore*core=mCoreFind(argv[1]); if(!core)return 1;
  core->init(core); mCoreInitConfig(core,NULL);
  unsigned w,h; core->desiredVideoDimensions(core,&w,&h);
  color_t*buf=malloc(w*h*sizeof(color_t)); core->setVideoBuffer(core,buf,w);
  mCoreLoadFile(core,argv[1]);
  if(argc>3){ struct VFile*sv=VFileOpen(argv[3],O_CREAT|O_RDWR); core->loadSave(core,sv);} 
  core->reset(core);
  FILE*s=fopen(argv[2],"r"); char cmd[64],arg[256]; int n;
  while(fscanf(s,"%63s",cmd)==1){
    if(!strcmp(cmd,"wait")){fscanf(s,"%d",&n);core->setKeys(core,0);for(int i=0;i<n;i++)core->runFrame(core);}
    else if(!strcmp(cmd,"press")){fscanf(s,"%255s %d",arg,&n);core->setKeys(core,keymap(arg));for(int i=0;i<n;i++)core->runFrame(core);core->setKeys(core,0);for(int i=0;i<6;i++)core->runFrame(core);}
    else if(!strcmp(cmd,"hold")){fscanf(s,"%255s %d",arg,&n);core->setKeys(core,keymap(arg));for(int i=0;i<n;i++)core->runFrame(core);}
    else if(!strcmp(cmd,"shot")){fscanf(s,"%255s",arg);FILE*o=fopen(arg,"wb");fprintf(o,"P6 %u %u 255\n",w,h);
      for(unsigned i=0;i<w*h;i++){color_t c=buf[i];unsigned char px[3]={c&0xFF,(c>>8)&0xFF,(c>>16)&0xFF};fwrite(px,1,3,o);}fclose(o);}
    else if(!strcmp(cmd,"savestate")){fscanf(s,"%255s",arg);struct VFile*v=VFileOpen(arg,O_CREAT|O_TRUNC|O_RDWR);mCoreSaveStateNamed(core,v,SAVESTATE_SAVEDATA);v->close(v);}
    else if(!strcmp(cmd,"loadstate")){fscanf(s,"%255s",arg);struct VFile*v=VFileOpen(arg,O_RDONLY);mCoreLoadStateNamed(core,v,SAVESTATE_SAVEDATA);v->close(v);}
  }
  core->deinit(core); return 0;}
