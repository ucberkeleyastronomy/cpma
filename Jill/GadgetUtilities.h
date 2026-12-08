/*
* GadgetUtilities.h
*=======================
*/

//particle types
#define GAS 0
#define HALO 1
#define DISK 2
#define BULGE 3
#define STARS 4
#define BNDY 5

//Snapshot header block
//   This is essentially all the data in the header.  There is on additional
//   field that I have defined: flag_allhsml. You will not need to worry
//   about it.
typedef struct GadgetHeader
{
  int      npart[6];
  double   mass[6];
  double   time;
  double   redshift;
  int      flag_sfr;
  int      flag_feedback;
  int      npartTotal[6];
  int      flag_cooling;
  int      num_files;
  double   BoxSize;
  double   Omega0;
  double   OmegaLambda;
  double   HubbleParam; 
  int 	   flag_stellarage;
  int      flag_metals;
  unsigned int npartTotalHighWord[6];
  int      flag_entropy_instead_u;
  int      flag_doubleprecision;
  int      flag_allhsml;
  char     fill[256- 6*4- 6*8- 2*8- 2*4- 6*4- 2*4 - 4*8-4*3-4*6-4-4];  /* fills to 256 Bytes */
} GadgetHeader;

//basic particle data
//   These get read directly from the Gadget snapshot, and are thus is the same
//   units as the data in the snapshot file itself.
typedef struct GadgetParticle 
{
  double  Pos[3];
  double  Vel[3];
  double  Mass;
  int    Type;
  unsigned int Id;

  double  Rho, U, P, h;
  double Ne, Nh;
  double Sfr, Age, Z;
  
  double Pot;
  double Acc[3];
} GadgetParticle;


//function prototypes

//ReadGadgetSnapshot and ReadGadgetMultiSnapshot
//  Parameters:
//   fname is the file name, H is a pointer to a header structure, 
//   nextra will tell the routine to allocate extra space beyond what is
//   required for the snapshot.
//  Result:
//   This will return a pointer to a newly allocated array of GadgetParticle
//   There will be as many in the array as the number in the snapshot + nextra
//   Caller assumes all responsibility for the allocated memory.
//   Returns a NULL pointer on a failure.
//  The difference between the first and second version is that the second
//   version is able to handle a file split among multiple files.
//   When you call either routine, you should not include the trailing .nn
//   for multi-part files.  For instance if the snapshots are 
//    "snap123.0, snap123.1, snap123.2 and snap123.3" then pass "snap123" to
//   these routines.  The first will automatically detect a multi-part file,
//   so in practice it is all you will need to use.
GadgetParticle * ReadGadgetSnapshot(char * fname, GadgetHeader * H, int nextra);
GadgetParticle * ReadGadgetMultiSnapshot(char * fname, GadgetHeader * H, int nextra);

//WriteGadgetSnapshot
//  Parameters:
//   fname is the file name to write to, P is the array of particle data and
//   H is the pointer to the header info
//  Result:
//   Writes a gadget snapshot containing the information needed in initial
//   conditions.  Returns a zero when the operation was a success
int WriteGadgetSnapshot(char * fname, GadgetParticle * P, GadgetHeader * H);
//WriteGadgetSnapshotFull
//  As above, but writes all the blocks out to the file, not just the minimal
//  set needed to operate as I.C.
int WriteGadgetSnapshotFull(char * fname, GadgetParticle * P, GadgetHeader * H);

