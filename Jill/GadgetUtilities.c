/*
* GadgetUtilities.c
*=======================
*/

#include <cstdio>
#include <cstdlib>
#include <cmath>
#include <cstring>
#include <sys/stat.h>
#include "GadgetUtilities.h"

//load a file - return pointer to data. H is filled by this function. data must be freed by caller
GadgetParticle * ReadGadgetSnapshot(char * fname, GadgetHeader * H, int nextra)
{
	FILE * fd;
	GadgetParticle * P;
	int dummy, Ntot, Nsph, i, massblock, j, k, Nstars, StarsOffset, Nmetals;
	int Noffset, itemsize, dbl, l;
	float store[3];
	char buf[300];
	struct stat sinf;
	
    //is the given file an actual file, or the start of the name of a multi-file
	if(stat(fname, &sinf))
	{
	    //now try adding a .0 to the end
	    sprintf(buf, "%s.0", fname);
	    if(stat(buf, &sinf))
	        return NULL;
	    return ReadGadgetMultiSnapshot(fname, H, nextra);
	}
	
	//open the file
	if(NULL == (fd = fopen(fname, "rb")))
		return NULL;
	
	//read in the header
	fread(&dummy, sizeof(dummy), 1, fd);
	if(1 != fread(H, sizeof(GadgetHeader), 1, fd))
	{
		fclose(fd);
		return NULL;
	}
	fread(&dummy, sizeof(dummy), 1, fd);
	
	//is it double precision?
	if(H->flag_doubleprecision)
	{
	    dbl = 1;
	    itemsize = sizeof(double);
	}
	else
	{
	    dbl = 0;
	    itemsize = sizeof(float);
	}
	
	//some numbers
	Nsph = H->npart[0];
	Ntot = H->npart[0]+H->npart[1]+H->npart[2]+H->npart[3]+H->npart[4]+H->npart[5];
	Nstars = H->npart[STARS];
	StarsOffset = H->npart[GAS] + H->npart[HALO] + H->npart[DISK] + H->npart[BULGE];
	Nmetals = Nsph + Nstars;
	
	//allocate memory
	if(NULL == (P = (GadgetParticle *)malloc(sizeof(GadgetParticle)*(Ntot+nextra))))
		return NULL;
	
	//read in position block
	fread(&dummy, sizeof(dummy), 1, fd);
	for(i = 0; i < Ntot; ++i)
	{
	    if(dbl)
		    fread(P[i].Pos, itemsize, 3, fd);
		else
		{
		    fread(store, itemsize, 3, fd);
		    for(l = 0; l < 3; ++l)
		        P[i].Pos[l] = (double)store[l];
		}
	}
	fread(&dummy, sizeof(dummy), 1, fd);
	
	//read in velocity block
	fread(&dummy, sizeof(dummy), 1, fd);
	for(i = 0; i < Ntot; ++i)
	{
	    if(dbl)
		    fread(P[i].Vel, itemsize, 3, fd);
		else
		{
		    fread(store, itemsize, 3, fd);
		    for(l = 0; l < 3; ++l)
		        P[i].Vel[l] = (double)store[l];
		}
	}
	fread(&dummy, sizeof(dummy), 1, fd);
	
	//read in Id
	fread(&dummy, sizeof(dummy), 1, fd);
	for(i = 0; i < Ntot; ++i)
	{
		fread(&(P[i].Id), sizeof(unsigned int), 1, fd);
	}
	fread(&dummy, sizeof(dummy), 1, fd);
	
	//read in masses if required
	massblock = 0;
	for(i = 0; i < 6; ++i)
	{
		if(H->mass[i] == 0 && H->npart[i] != 0)
			massblock = 1;
	}
	if(massblock)
		fread(&dummy, sizeof(dummy), 1, fd);
	//fill the masses in
	for(i = 0, j = 0; i < 6; ++i)
	{
		if(H->mass[i] != 0.0)
		{
			for(k = 0; k < H->npart[i]; ++k, ++j)
			{
				P[j].Mass = H->mass[i];
				P[j].Type = i;
			}
		}
		else
		{
			for(k = 0; k < H->npart[i]; ++k, ++j)
			{
			    if(dbl)
				    fread(&(P[j].Mass),itemsize,1,fd);
				else
				{
				    fread(store, itemsize, 1, fd);
				    P[j].Mass = (double)store[0];
				}
				P[j].Type = i;
			}
		}
	}
	if(massblock)
		fread(&dummy, sizeof(dummy), 1, fd);
	
	//read in u
	if(Nsph)
	{
		fread(&dummy, sizeof(dummy), 1, fd);
		for(i = 0; i < Nsph; ++i)
		{
		    if(dbl)
			    fread(&(P[i].U),itemsize,1,fd);
			else
			{
			    fread(store, itemsize, 1, fd);
			    P[i].U = (double)store[0];
			}
		}
		fread(&dummy, sizeof(dummy), 1, fd);
	}
	
	//read in rho
	if(Nsph)
	{
		fread(&dummy, sizeof(dummy), 1, fd);
		for(i = 0; i < Nsph; ++i)
		{
		    if(dbl)
			    fread(&(P[i].Rho),itemsize,1,fd);
			else
			{
			    fread(store, itemsize, 1, fd);
			    P[i].Rho = (double)store[0];
			}
		}
		fread(&dummy, sizeof(dummy), 1, fd);
	}
	
	//Ne
	if(H->flag_cooling && Nsph)
	{
		fread(&dummy, sizeof(dummy), 1, fd);
		for(i = 0; i < Nsph; ++i)
		{
		    if(dbl)
			    fread(&(P[i].Ne),itemsize,1,fd);
			else
			{
			    fread(store, itemsize, 1, fd);
			    P[i].Ne = (double)store[0];
			}
		}
		fread(&dummy, sizeof(dummy), 1, fd);
	}
	
	//Nh
	if(H->flag_cooling && Nsph)
	{
		fread(&dummy, sizeof(dummy), 1, fd);
		for(i = 0; i < Nsph; ++i)
		{
		    if(dbl)
			    fread(&(P[i].Nh),itemsize,1,fd);
			else
			{
			    fread(store, itemsize, 1, fd);
			    P[i].Nh = (double)store[0];
			}
		}
		fread(&dummy, sizeof(dummy), 1, fd);
	}
	
	//read in h
	if(Nsph)
	{
		fread(&dummy, sizeof(dummy), 1, fd);
		for(i = 0; i < Nsph; ++i)
		{
		    if(dbl)
			    fread(&(P[i].h),itemsize,1,fd);
			else
			{
			    fread(store, itemsize, 1, fd);
			    P[i].h = (double)store[0];
			}
		}
		fread(&dummy, sizeof(dummy), 1, fd);
	}
	
	//Sfr
	if(H->flag_sfr && Nsph)
	{
		fread(&dummy, sizeof(dummy), 1, fd);
		for(i = 0; i < Nsph; ++i)
		{
		    if(dbl)
			    fread(&(P[i].Sfr),itemsize,1,fd);
			else
			{
			    fread(store, itemsize, 1, fd);
			    P[i].Sfr = (double)store[0];
			}
		}
		fread(&dummy, sizeof(dummy), 1, fd);
	}
	
	//Age
	if(H->flag_stellarage && Nstars)
	{
		fread(&dummy, sizeof(dummy), 1, fd);
		for(i = 0; i < Nstars; ++i)
		{
		    if(dbl)
			    fread(&(P[i+StarsOffset].Age),itemsize,1,fd);
			else
			{
			    fread(store, itemsize, 1, fd);
			    P[i+StarsOffset].Age = (double)store[0];
			}
		}
		fread(&dummy, sizeof(dummy), 1, fd);
	}
	
	//Z
	if(H->flag_metals && Nmetals)
	{
		fread(&dummy, sizeof(dummy), 1, fd);
		for(i = 0; i < Nsph; ++i)
		{
		    if(dbl)
			    fread(&(P[i].Z),itemsize,1,fd);
			else
			{
			    fread(store, itemsize, 1, fd);
			    P[i].Z = (double)store[0];
			}
		}
		for(i = 0; i < Nstars; ++i)
		{
		    if(dbl)
			    fread(&(P[i+StarsOffset].Z),itemsize,1,fd);
			else
			{
			    fread(store, itemsize, 1, fd);
			    P[i+StarsOffset].Z = (double)store[0];
			}
		}
		fread(&dummy, sizeof(dummy), 1, fd);
	}
	
	//potential
	fread(&dummy, sizeof(dummy), 1, fd);
	for(i = 0; i < Ntot; ++i)
	{
	    if(dbl)
		    fread(&(P[i].Pot),itemsize,1,fd);
		else
		{
		    fread(store, itemsize, 1, fd);
		    P[i].Pot = (double)store[0];
		}
	}
	fread(&dummy, sizeof(dummy), 1, fd);
	
	//all the hsml
	if(H->flag_allhsml)
	{
	    fread(&dummy, sizeof(dummy), 1, fd);
	    for(i = 0; i < Ntot; ++i)
	    {
	        if(dbl)
	            fread(&(P[i].h), itemsize, 1, fd);
	        else
	        {
	            fread(store, itemsize, 1, fd);
	            P[i].h = (double)store[0];
	        }
	    }
	    fread(&dummy, sizeof(dummy), 1, fd);   
	}
	
	//acceleration
	if(1 == fread(&dummy, sizeof(dummy), 1, fd))
	{
        for(i = 0; i < Ntot; ++i)
        {
            if(dbl)
                fread(&(P[i].Acc), itemsize, 3, fd);
            else
            {
                fread(store, itemsize, 3, fd);
                P[i].Acc[0] = store[0];
                P[i].Acc[1] = store[1];
                P[i].Acc[2] = store[2];
            }
        }
	    fread(&dummy, sizeof(dummy), 1, fd);
    }
	
	fclose(fd);
	
	return P;
}

//this should never have to be called by the user, as the other should 
GadgetParticle * ReadGadgetMultiSnapshot(char * fname, GadgetHeader * H, int nextra)
{
    FILE * fd;
    int filecount, i, j, snapnum, dummy, file, type, massblock;
    GadgetParticle * P;
    char buf[300];
    char * numberend;
    int nsph, nhalo, ndisk, nbulge, nstars, nbh, ntot, dbl, l, itemsize;
    int index[6];
    float store[3];
    
    //first, auto detect # of files by loading the header for the 0 file
    sprintf(buf, "%s.%d", fname, 0);
    fd = fopen(buf, "rb");
    if(fd == NULL)
        return NULL;
    fread(&dummy, sizeof(dummy), 1, fd);
    fread(H, sizeof(GadgetHeader), 1, fd);
    fclose(fd);
    filecount = H->num_files;
    
    //some setup
    nsph = H->npartTotal[0];
    nhalo = H->npartTotal[1];
    ndisk = H->npartTotal[2];
    nbulge = H->npartTotal[3];
    nstars = H->npartTotal[4];
    nbh = H->npartTotal[5];
    ntot = nsph + nhalo + ndisk + nbulge + nstars + nbh;
    index[0] = 0;
    index[1] = nsph;
    index[2] = nsph + nhalo;
    index[3] = nsph + nhalo + ndisk;
    index[4] = nsph + nhalo + ndisk + nbulge;
    index[5] = nsph + nhalo + ndisk + nbulge + nstars;

    //allocate space for the information
    if(NULL == (P = (GadgetParticle *)malloc(sizeof(GadgetParticle)*(ntot+nextra))))
        return NULL;
        
    //double or not
    if(H->flag_doubleprecision)
    {
        dbl = 1;
        itemsize = sizeof(double);
    }
    else
    {
        dbl = 0;
        itemsize = sizeof(float);
    }
    
    //then loop over the files
    for(file = 0; file < filecount; ++file)
    {
        //create the file name and open it
        sprintf(buf, "%s.%d", fname, file);
        if(NULL == (fd = fopen(buf, "rb")))
            return NULL;
        //header
        fread(&dummy, sizeof(dummy), 1, fd);
	    if(1 != fread(H, sizeof(GadgetHeader), 1, fd))
	    {
		    fclose(fd);
		    return NULL;
	    }
	    fread(&dummy, sizeof(dummy), 1, fd);
	    
	    //read in position block
	    fread(&dummy, sizeof(dummy), 1, fd);
	    for(type = 0; type < 6; ++type)
	    {
	        for(i = 0, j = index[type]; i < H->npart[type]; ++i, ++j)
	        {
	            if(dbl)
		            fread(P[j].Pos, itemsize, 3, fd);
		        else
		        {
		            fread(store, itemsize, 3, fd);
		            for(l = 0; l < 3; ++l)
		                P[j].Pos[l] = (double)store[l];
		        }
	        }
	    }
	    fread(&dummy, sizeof(dummy), 1, fd);
	
	    //read in velocity block
	    fread(&dummy, sizeof(dummy), 1, fd);
	    for(type = 0; type < 6; ++type)
	    {
	        for(i = 0, j = index[type]; i < H->npart[type]; ++i, ++j)
	        {
		        if(dbl)
		            fread(P[j].Vel, itemsize, 3, fd);
		        else
		        {
		            fread(store, itemsize, 3, fd);
		            for(l = 0; l < 3; ++l)
		                P[j].Vel[l] = (double)store[l];
		        }
	        }
	    }
	    fread(&dummy, sizeof(dummy), 1, fd);
	
	    //read in Id
	    fread(&dummy, sizeof(dummy), 1, fd);
	    for(type = 0; type < 6; ++type)
	    {
	        for(i = 0, j = index[type]; i < H->npart[type]; ++i, ++j)
	        {
		        fread(&(P[j].Id), sizeof(unsigned int), 1, fd);
	        }
	    }
	    fread(&dummy, sizeof(dummy), 1, fd);
	    	    
	    //read in masses if required
	    massblock = 0;
	    for(type = 0; type < 6; ++type)
	    {
		    if(H->mass[type] == 0 && H->npart[type] != 0)
			    massblock = 1;
	    }
	    if(massblock)
		    fread(&dummy, sizeof(dummy), 1, fd);
	    //fill the masses in
	    for(type = 0; type < 6; ++type)
	    {
		    if(H->mass[type] != 0.0)
		    {
			    for(i = 0, j = index[type]; i < H->npart[type]; ++i, ++j)
			    {
				    P[j].Mass = H->mass[type];
				    P[j].Type = type;
			    }
		    }
		    else
		    {
			    for(i = 0, j = index[type]; i < H->npart[type]; ++i, ++j)
			    {
			        if(dbl)
				        fread(&(P[j].Mass),itemsize,1,fd);
				    else
				    {
				        fread(store, itemsize, 1, fd);
				        P[j].Mass = (double)store[0];
				    }
				    P[j].Type = type;
			    }
		    }
	    }
	    if(massblock)
		    fread(&dummy, sizeof(dummy), 1, fd);
		
		//read in u
	    if(H->npart[0])
	    {
		    fread(&dummy, sizeof(dummy), 1, fd);
		    for(i = 0, j = index[0]; i < H->npart[0]; ++i, ++j)
		    {
		        if(dbl)
   			        fread(&(P[j].U),itemsize,1,fd);
   			    else
   			    {
   			        fread(store, itemsize, 1, fd);
   			        P[j].U = (double)store[0];
   			    }
		    }
		    fread(&dummy, sizeof(dummy), 1, fd);
	    }
	
	    //read in rho
	    if(H->npart[0])
	    {
		    fread(&dummy, sizeof(dummy), 1, fd);
		    for(i = 0, j = index[0]; i < H->npart[0]; ++i, ++j)
			{
		        if(dbl)
   			        fread(&(P[j].Rho),itemsize,1,fd);
   			    else
   			    {
   			        fread(store, itemsize, 1, fd);
   			        P[j].Rho = (double)store[0];
   			    }
		    }
		    fread(&dummy, sizeof(dummy), 1, fd);
	    }
	
	    //Ne
	    if(H->flag_cooling && H->npart[0])
	    {
		    fread(&dummy, sizeof(dummy), 1, fd);
		    for(i = 0, j = index[0]; i < H->npart[0]; ++i, ++j)
			{
		        if(dbl)
   			        fread(&(P[j].Ne),itemsize,1,fd);
   			    else
   			    {
   			        fread(store, itemsize, 1, fd);
   			        P[j].Ne = (double)store[0];
   			    }
		    }
		    fread(&dummy, sizeof(dummy), 1, fd);
	    }
	
	    //Nh
	    if(H->flag_cooling && H->npart[0])
	    {
		    fread(&dummy, sizeof(dummy), 1, fd);
		    for(i = 0, j = index[0]; i < H->npart[0]; ++i, ++j)
			{
		        if(dbl)
   			        fread(&(P[j].Nh),itemsize,1,fd);
   			    else
   			    {
   			        fread(store, itemsize, 1, fd);
   			        P[j].Nh = (double)store[0];
   			    }
		    }
		    fread(&dummy, sizeof(dummy), 1, fd);
	    }
	
	    //read in h
	    if(H->npart[0])
	    {
		    fread(&dummy, sizeof(dummy), 1, fd);
		    for(i = 0, j = index[0]; i < H->npart[0]; ++i, ++j)
			{
		        if(dbl)
   			        fread(&(P[j].h),itemsize,1,fd);
   			    else
   			    {
   			        fread(store, itemsize, 1, fd);
   			        P[j].h = (double)store[0];
   			    }
		    }
		    fread(&dummy, sizeof(dummy), 1, fd);
	    }
	
	    //Sfr
	    if(H->flag_sfr && H->npart[0])
	    {
		    fread(&dummy, sizeof(dummy), 1, fd);
		    for(i = 0, j = index[0]; i < H->npart[0]; ++i, ++j)
			{
		        if(dbl)
   			        fread(&(P[j].Sfr),itemsize,1,fd);
   			    else
   			    {
   			        fread(store, itemsize, 1, fd);
   			        P[j].Sfr = (double)store[0];
   			    }
		    }
		    fread(&dummy, sizeof(dummy), 1, fd);
	    }
	
	    //Age
	    if(H->flag_stellarage && H->npart[4])
	    {
		    fread(&dummy, sizeof(dummy), 1, fd);
		    for(i = 0, j = index[4]; i < H->npart[4]; ++i, ++j)
			{
		        if(dbl)
   			        fread(&(P[j].Age),itemsize,1,fd);
   			    else
   			    {
   			        fread(store, itemsize, 1, fd);
   			        P[j].Age = (double)store[0];
   			    }
		    }
		    fread(&dummy, sizeof(dummy), 1, fd);
	    }
	
	    //Z
	    if(H->flag_metals && (H->npart[0] + H->npart[4]))
	    {
		    fread(&dummy, sizeof(dummy), 1, fd);
		    for(i = 0, j = index[0]; i < H->npart[0]; ++i, ++j)
			{
		        if(dbl)
   			        fread(&(P[j].Z),itemsize,1,fd);
   			    else
   			    {
   			        fread(store, itemsize, 1, fd);
   			        P[j].Z = (double)store[0];
   			    }
		    }
			for(i = 0, j = index[4]; i < H->npart[4]; ++i, ++j)
			{
		        if(dbl)
   			        fread(&(P[j].Z),itemsize,1,fd);
   			    else
   			    {
   			        fread(store, itemsize, 1, fd);
   			        P[j].Z = (double)store[0];
   			    }
		    }
		    fread(&dummy, sizeof(dummy), 1, fd);
	    }
	
	    //potential
	    fread(&dummy, sizeof(dummy), 1, fd);
	    for(type = 0; type < 6; ++type)
	    {
	        for(i = 0, j = index[type]; i < H->npart[type]; ++i, ++j)
		    {
		        if(dbl)
   			        fread(&(P[j].Pot),itemsize,1,fd);
   			    else
   			    {
   			        fread(store, itemsize, 1, fd);
   			        P[j].Pot = (double)store[0];
   			    }
		    }
		}
	    fread(&dummy, sizeof(dummy), 1, fd);
	    
	    //all the hsml
	    if(H->flag_allhsml)
	    {
	        fread(&dummy, sizeof(dummy), 1, fd);
	        for(type = 0; type < 6; ++type)
	        {
	            for(i = 0, j = index[type]; i < H->npart[type]; ++i, ++j)
		        {
		            if(dbl)
       			        fread(&(P[j].h),itemsize,1,fd);
       			    else
       			    {
       			        fread(store, itemsize, 1, fd);
       			        P[j].h = (double)store[0];
       			    }
		        }
		    }
	        fread(&dummy, sizeof(dummy), 1, fd);
	    }
	    
	    //acceleration
	    if(1 == fread(&dummy, sizeof(dummy), 1, fd))
	    {
	        for(type = 0; type < 6; ++type)
	        {
	            for(i = 0, j = index[type]; i < H->npart[type]; ++i, ++j)
		        {
		            if(dbl)
       			        fread(&(P[j].Acc),itemsize,3,fd);
       			    else
       			    {
       			        fread(store, itemsize, 3, fd);
       			        P[j].Acc[0] = (double)store[0];
       			        P[j].Acc[1] = (double)store[1];
       			        P[j].Acc[2] = (double)store[2];
       			    }
		        }
		    }
	        fread(&dummy, sizeof(dummy), 1, fd);
	    }
		    
		//close the file
		fclose(fd);
		    
		//advance the indexstart
		for(type = 0; type < 6; ++type)
		    index[type] += H->npart[type];
    }
    
    //ok, so P should be full at this point.  All that is left is to make the
    // header right.
    for(type = 0; type < 6; ++type)
        H->npart[type] = H->npartTotal[type];
    H->num_files = 1;
        
    //return
    return P;
}

//puts out the data
int WriteGadgetSnapshot(char * fname, GadgetParticle * P, GadgetHeader * H)
{
	FILE * fd;
	int dummy, NTOT, NSPH;
	int i, j, a;
	int massblock;
	float store[3];
	int dbl, itemsize, l;
	
	//find NTOT
	NSPH = H->npart[0];
	NTOT = 0;
	for(i = 0; i < 6; ++i)
		NTOT += H->npart[i];
	
	//open the file
	if(NULL == (fd = fopen(fname, "wb")))
		return 1;
	
	//write the header
	dummy = 256;
	fwrite(&dummy, sizeof(dummy), 1, fd);
	fwrite(H, sizeof(GadgetHeader), 1, fd);
	fwrite(&dummy, sizeof(dummy), 1, fd);
	
	//double or float
	if(H->flag_doubleprecision)
	{
	    dbl = 1;
	    itemsize = sizeof(double);
	}
	else
	{
	    dbl = 0;
	    itemsize = sizeof(float);
	}
	
	//do each block in turn - position
	dummy = itemsize*3*NTOT;
	fwrite(&dummy, sizeof(dummy), 1, fd);
	if(dbl)
	    for(j = 0; j < NTOT; ++j)
		    fwrite(P[j].Pos,itemsize,3,fd);
    else
    {
        for(j = 0; j < NTOT; ++j)
        {
            for(l = 0; l < 3; ++l)
                store[l] = (float)P[j].Pos[l];
            fwrite(store, itemsize, 3, fd);
        }
    }
	fwrite(&dummy, sizeof(dummy), 1, fd);
	
	//velocity
	dummy = itemsize*3*NTOT;
	fwrite(&dummy, sizeof(dummy), 1, fd);
	if(dbl)
	    for(j = 0; j < NTOT; ++j)
		    fwrite(P[j].Vel,itemsize,3,fd);
    else
    {
        for(j = 0; j < NTOT; ++j)
        {
            for(l = 0; l < 3; ++l)
                store[l] = (float)P[j].Vel[l];
            fwrite(store, itemsize, 3, fd);
        }
    }
	fwrite(&dummy, sizeof(dummy), 1, fd);
	
	//Id
	dummy = sizeof(unsigned int)*NTOT;
	fwrite(&dummy, sizeof(dummy), 1, fd);
	for(j = 0; j < NTOT; ++j)
		fwrite(&(P[j].Id),sizeof(unsigned int),1,fd);
	fwrite(&dummy, sizeof(dummy), 1, fd);
	
	//mass block?
	massblock = 0;
	for(i = 0; i < 6; ++i)
	{
		if(H->mass[i] == 0)
			massblock += H->npart[i];
	}
	if(massblock)
	{
		dummy = itemsize*massblock;
		fwrite(&dummy, sizeof(dummy), 1, fd);
		a = 0;
		for(i = 0; i < 6; ++i)
		{
			if(H->mass[i] == 0)
			{
			    if(dbl)
				    for(j = 0; j < H->npart[i]; ++j, ++a)
					    fwrite(&(P[a].Mass),itemsize,1,fd);
				else
				{
				    for(j = 0; j < H->npart[i]; ++j, ++a)
				    {
				        store[0] = (float)P[a].Mass;
					    fwrite(store,itemsize,1,fd);
					}
				}
			}
			else
				a += H->npart[i];
		}
		fwrite(&dummy, sizeof(dummy), 1, fd);
	}
	
	//U
	if(NSPH)
	{
		dummy = itemsize*NSPH;
		fwrite(&dummy, sizeof(dummy), 1, fd);
		if(dbl)
		    for(i = 0; i < H->npart[0]; ++i)
			    fwrite(&(P[i].U),itemsize,1,fd);
		else
		{
		    for(i = 0; i < H->npart[0]; ++i)
		    {
		        store[0] = (float)P[i].U;
			    fwrite(store,itemsize,1,fd);
			}
		}
		fwrite(&dummy, sizeof(dummy), 1, fd);
	}
	
	//close the file
	fclose(fd);
	
	return 0;
}

int WriteGadgetSnapshotFull(char * fname, GadgetParticle * P, GadgetHeader * H)
{
	FILE * fd;
	int dummy, NTOT, NSPH;
	int i, j, a;
	int massblock;
	float store[3];
	int dbl, itemsize, l, StarsOffset;
	
	//find NTOT
	NSPH = H->npart[0];
	NTOT = 0;
	for(i = 0; i < 6; ++i)
		NTOT += H->npart[i];
    StarsOffset = H->npart[0] + H->npart[1] + H->npart[2] + H->npart[3];
	
	//open the file
	if(NULL == (fd = fopen(fname, "wb")))
		return 1;
	
	//write the header
	dummy = 256;
	fwrite(&dummy, sizeof(dummy), 1, fd);
	fwrite(H, sizeof(GadgetHeader), 1, fd);
	fwrite(&dummy, sizeof(dummy), 1, fd);
	
	//double or float
	if(H->flag_doubleprecision)
	{
	    dbl = 1;
	    itemsize = sizeof(double);
	}
	else
	{
	    dbl = 0;
	    itemsize = sizeof(float);
	}
	
	//do each block in turn - position
	dummy = itemsize*3*NTOT;
	fwrite(&dummy, sizeof(dummy), 1, fd);
	if(dbl)
	    for(j = 0; j < NTOT; ++j)
		    fwrite(P[j].Pos,itemsize,3,fd);
	else
	{
	    for(j = 0; j < NTOT; ++j)
	    {
	        for(l = 0; l < 3; ++l)
	            store[l] = (float)P[j].Pos[l];
	        fwrite(store, itemsize, 3, fd);
	    }
	}
	fwrite(&dummy, sizeof(dummy), 1, fd);
	
	//velocity
	dummy = itemsize*3*NTOT;
	fwrite(&dummy, sizeof(dummy), 1, fd);
	if(dbl)
	    for(j = 0; j < NTOT; ++j)
		    fwrite(P[j].Vel,itemsize,3,fd);
	else
	{
	    for(j = 0; j < NTOT; ++j)
	    {
	        for(l = 0; l < 3; ++l)
	            store[l] = (float)P[j].Vel[l];
	        fwrite(store, itemsize, 3, fd);
	    }
	}
	fwrite(&dummy, sizeof(dummy), 1, fd);
	
	//Id
	dummy = sizeof(unsigned int)*NTOT;
	fwrite(&dummy, sizeof(dummy), 1, fd);
	for(j = 0; j < NTOT; ++j)
		fwrite(&(P[j].Id),sizeof(unsigned int),1,fd);
	fwrite(&dummy, sizeof(dummy), 1, fd);
	
	//mass block?
	massblock = 0;
	for(i = 0; i < 6; ++i)
	{
		if(H->mass[i] == 0)
			massblock += H->npart[i];
	}
	if(massblock)
	{
		dummy = itemsize*massblock;
		fwrite(&dummy, sizeof(dummy), 1, fd);
		a = 0;
		for(i = 0; i < 6; ++i)
		{
			if(H->mass[i] == 0)
			{
			    if(dbl)
				    for(j = 0; j < H->npart[i]; ++j, ++a)
					    fwrite(&(P[a].Mass),itemsize,1,fd);
			    else
			    {
			        for(j = 0; j < H->npart[i]; ++j, ++a)
			        {
			            store[0] = (float)P[a].Mass;
			            fwrite(store, itemsize, 1, fd);
			        }
			    }
			}
			else
				a += H->npart[i];
		}
		fwrite(&dummy, sizeof(dummy), 1, fd);
	}
	
	//U
	if(NSPH)
	{
		dummy = itemsize*NSPH;
		fwrite(&dummy, sizeof(dummy), 1, fd);
		if(dbl)
		    for(i = 0; i < H->npart[0]; ++i)
			    fwrite(&(P[i].U),itemsize,1,fd);
		else
		{
		    for(i = 0; i < H->npart[0]; ++i)
		    {
		        store[0] = (float)P[i].U;
		        fwrite(store, itemsize, 1, fd);
		    }
		}
		fwrite(&dummy, sizeof(dummy), 1, fd);
	}
	
	//Rho
	if(NSPH)
	{
		dummy = itemsize*NSPH;
		fwrite(&dummy, sizeof(dummy), 1, fd);
		if(dbl)
		    for(i = 0; i < H->npart[0]; ++i)
			    fwrite(&(P[i].Rho),itemsize,1,fd);
		else
		{
		    for(i = 0; i < H->npart[0]; ++i)
		    {
		        store[0] = (float)P[i].Rho;
		        fwrite(store, itemsize, 1, fd);
		    }
		}
		fwrite(&dummy, sizeof(dummy), 1, fd);
	}
	
	//Ne
	if(NSPH && H->flag_cooling)
	{
		dummy = itemsize*NSPH;
		fwrite(&dummy, sizeof(dummy), 1, fd);
		if(dbl)
		    for(i = 0; i < H->npart[0]; ++i)
			    fwrite(&(P[i].Ne),itemsize,1,fd);
		else
		{
		    for(i = 0; i < H->npart[0]; ++i)
		    {
		        store[0] = (float)P[i].Ne;
		        fwrite(store, itemsize, 1, fd);
		    }
		}
		fwrite(&dummy, sizeof(dummy), 1, fd);
	}
	
	//Nh
	if(NSPH && H->flag_cooling)
	{
		dummy = itemsize*NSPH;
		fwrite(&dummy, sizeof(dummy), 1, fd);
		if(dbl)
		    for(i = 0; i < H->npart[0]; ++i)
			    fwrite(&(P[i].Nh),itemsize,1,fd);
		else
		{
		    for(i = 0; i < H->npart[0]; ++i)
		    {
		        store[0] = (float)P[i].Nh;
		        fwrite(store, itemsize, 1, fd);
		    }
		}
		fwrite(&dummy, sizeof(dummy), 1, fd);
	}
	
	//h
	if(NSPH)
	{
		dummy = itemsize*NSPH;
		fwrite(&dummy, sizeof(dummy), 1, fd);
		if(dbl)
		    for(i = 0; i < H->npart[0]; ++i)
			    fwrite(&(P[i].h),itemsize,1,fd);
		else
		{
		    for(i = 0; i < H->npart[0]; ++i)
		    {
		        store[0] = (float)P[i].h;
		        fwrite(store, itemsize, 1, fd);
		    }
		}
		fwrite(&dummy, sizeof(dummy), 1, fd);
	}
	
	//Sfr
	if(NSPH && H->flag_sfr)
	{
		dummy = itemsize*NSPH;
		fwrite(&dummy, sizeof(dummy), 1, fd);
		if(dbl)
		    for(i = 0; i < H->npart[0]; ++i)
			    fwrite(&(P[i].Sfr),itemsize,1,fd);
		else
		{
		    for(i = 0; i < H->npart[0]; ++i)
		    {
		        store[0] = (float)P[i].Sfr;
		        fwrite(store, itemsize, 1, fd);
		    }
		}
		fwrite(&dummy, sizeof(dummy), 1, fd);
	}
	
	//Age
	if((H->npart[4]) && H->flag_stellarage)
	{
		dummy = itemsize*(H->npart[4]);
		fwrite(&dummy, sizeof(dummy), 1, fd);
	    if(dbl)
		    for(i = 0, j = StarsOffset; i < H->npart[4]; ++i, ++j)
			    fwrite(&(P[j].Age),itemsize,1,fd);
		else
		{
		    for(i = 0, j = StarsOffset; i < H->npart[4]; ++i, ++j)
		    {
		        store[0] = (float)P[j].Age;
		        fwrite(store, itemsize, 1, fd);
		    }
		}
		fwrite(&dummy, sizeof(dummy), 1, fd);
	}
	
	//Z
	if(NSPH && H->flag_metals)
	{
		dummy = itemsize*(NSPH+H->npart[4]);
		fwrite(&dummy, sizeof(dummy), 1, fd);
		if(dbl)
		    for(i = 0; i < H->npart[0]; ++i)
			    fwrite(&(P[i].Z),itemsize,1,fd);
		else
		{
		    for(i = 0; i < H->npart[0]; ++i)
		    {
		        store[0] = (float)P[i].Z;
		        fwrite(store, itemsize, 1, fd);
		    }
		}
		if(dbl)
		    for(i = 0; i < H->npart[4]; ++i)
			    fwrite(&(P[i+StarsOffset].Z),itemsize,1,fd);
		else
		{
		    for(i = 0; i < H->npart[4]; ++i)
		    {
		        store[0] = (float)P[i+StarsOffset].Z;
		        fwrite(store, itemsize, 1, fd);
		    }
		}
		fwrite(&dummy, sizeof(dummy), 1, fd);
	}
	
	//potential
	dummy = itemsize*NTOT;
	fwrite(&dummy, sizeof(dummy), 1, fd);
	if(dbl)
		for(i = 0; i < NTOT; ++i)
		    fwrite(&(P[i].Pot),itemsize,1,fd);
	else
	{
	    for(i = 0; i < NTOT; ++i)
	    {
	        store[0] = (float)P[i].Pot;
	        fwrite(store, itemsize, 1, fd);
	    }
	}
	fwrite(&dummy, sizeof(dummy), 1, fd);
	
	//all the hsml
	if(H->flag_allhsml)
	{
	    dummy = itemsize*NTOT;
	    fwrite(&dummy, sizeof(dummy), 1, fd);
	    if(dbl)
		    for(i = 0; i < NTOT; ++i)
		        fwrite(&(P[i].h),itemsize,1,fd);
	    else
	    {
	        for(i = 0; i < NTOT; ++i)
	        {
	            store[0] = (float)P[i].h;
	            fwrite(store, itemsize, 1, fd);
	        }
	    }
	    fwrite(&dummy, sizeof(dummy), 1, fd);
	}
	
	//acceleration
	dummy = itemsize*NTOT*3;
	fwrite(&dummy, sizeof(dummy), 1, fd);
	if(dbl)
		for(i = 0; i < NTOT; ++i)
		    fwrite(&(P[i].Acc),itemsize,3,fd);
	else
	{
	    for(i = 0; i < NTOT; ++i)
	    {
	        store[0] = (float)P[i].Acc[0];
	        store[1] = (float)P[i].Acc[1];
	        store[2] = (float)P[i].Acc[2];
	        fwrite(store, itemsize, 3, fd);
	    }
	}
	fwrite(&dummy, sizeof(dummy), 1, fd);
	
	//close the file
	fclose(fd);
	
	return 0;
}

