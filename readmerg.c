#include<stdio.h>
#include<stdlib.h>

struct Tree
{
     int   Np;
     int   Len_z0;
     float pos_z0[3];
     float vel_z0[3];
     int   Len_if;
     float pos_if[3];
     float vel_if[3];
     int   Len_is;
     float pos_is[3];
     float vel_is[3];
     int   Len_it;
     float pos_it[3];
     float vel_it[3];
} *tree;

int j;

int main(int argc, char **argv)
{
   int ntree;
   char filename[256];
   FILE *fd;

   if(argc!=2)
   {
      printf("Usage: readmerg filename\n");
      exit(0);
   }
   strcpy(filename,argv[1]);
   if(!(fd=fopen(filename,"rb")))
   {
      printf("Failed to open the file $s\n",filename);
      exit (0);
   }
   fread(&ntree,sizeof(int),1,fd);
   /*   if(!(tree=malloc(ntree*sizeof(struct Tree))))
   {
      printf("Failed to allocate memory\n");
      exit (0);
      } */
   fread(&tree[0],sizeof(struct Tree),ntree,fd);
   fclose(fd);
   /*   printf("sizeof(ntree)=%d",sizeof(ntree));
  printf("sizeof(struct Tree)=%d",sizeof(struct Tree));
  printf("ntree=%d",ntree); */
	for(j=0;j<ntree;j++){
   printf("%d %d %d %d %d\n",tree[j].Len_z0,tree[j].Len_if,tree[j].Len_is,tree[j].Len_it,tree[j].Np);
	}
   /*     printf("Total number of progenitor for the most massive halo=%d\n",tree[j].Np);
 printf("%d %d %d %d\n",tree[1].Len_z0,tree[1].Len_if,tree[1].Len_is,tree[1].Len_it);
    */
}

