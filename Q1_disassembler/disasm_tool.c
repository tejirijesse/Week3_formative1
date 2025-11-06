#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <libgen.h>
#include <errno.h>

static int is_elf(const char *p){
    FILE *f=fopen(p,"rb"); if(!f) return 0;
    unsigned char m[4]; size_t n=fread(m,1,4,f); fclose(f);
    return n==4 && m[0]==0x7f && m[1]=='E' && m[2]=='L' && m[3]=='F';
}

static int is_macho_or_fat(const char *p){
    FILE *f=fopen(p,"rb"); if(!f) return 0;
    unsigned char m[4]; size_t n=fread(m,1,4,f); fclose(f);
    if(n!=4) return 0;
    /* Mach-O 32/64 (both endians) */
    int macho =
       (m[0]==0xCF&&m[1]==0xFA&&m[2]==0xED&&m[3]==0xFE) || /* MH_MAGIC_64 */
       (m[0]==0xCE&&m[1]==0xFA&&m[2]==0xED&&m[3]==0xFE) || /* MH_MAGIC    */
       (m[0]==0xFE&&m[1]==0xED&&m[2]==0xFA&&m[3]==0xCF) ||
       (m[0]==0xFE&&m[1]==0xED&&m[2]==0xFA&&m[3]==0xCE);
    /* FAT (universal) 32/64 (both endians) */
    int fat =
       (m[0]==0xCA&&m[1]==0xFE&&m[2]==0xBA&&m[3]==0xBE) || /* FAT_MAGIC     */
       (m[0]==0xBE&&m[1]==0xBA&&m[2]==0xFE&&m[3]==0xCA) || /* FAT_CIGAM     */
       (m[0]==0xCA&&m[1]==0xFE&&m[2]==0xBA&&m[3]==0xBF) || /* FAT_MAGIC_64  */
       (m[0]==0xBF&&m[1]==0xBA&&m[2]==0xFE&&m[3]==0xCA);   /* FAT_CIGAM_64  */
    return macho || fat;
}

int main(int argc,char**argv){
    if(argc!=2){ fprintf(stderr,"usage: %s <binary>\n",argv[0]); return 1; }
    const char *bin=argv[1];

    char *dup=strdup(bin);
    char *base=basename(dup);
    char outname[1024]; snprintf(outname,sizeof(outname),"%s.txt",base);

    char cmd[2048];
    if(is_elf(bin)){
        snprintf(cmd,sizeof(cmd),"objdump -d -j .text '%s'",bin);
    }else if(is_macho_or_fat(bin)){
        snprintf(cmd,sizeof(cmd),"otool -tvV -s __TEXT __text '%s'",bin);
    }else{
        fprintf(stderr,"unsupported binary format: %s\n",bin);
        free(dup); return 2;
    }

    FILE *pin=popen(cmd,"r");
    if(!pin){ fprintf(stderr,"popen failed: %s\n",strerror(errno)); free(dup); return 3; }
    FILE *out=fopen(outname,"w");
    if(!out){ fprintf(stderr,"open %s failed: %s\n",outname,strerror(errno)); pclose(pin); free(dup); return 4; }

    char buf[4096];
    while(fgets(buf,sizeof(buf),pin)) fputs(buf,out);
    fclose(out);
    if(pclose(pin)==-1){ fprintf(stderr,"pclose failed\n"); free(dup); return 5; }
    printf("saved %s\n",outname);
    free(dup);
    return 0;
}
