//normal C stuff
#include <cstdio>
#include <cmath>
#include <cstdlib>
#include <cstring>
#include <ctime>

//my stuff
#include "../GadgetUtilities.h"

int main(int argc, char ** argv)
{
    if(argc < 3)
    {
        fprintf(stderr, "Usage: %s dir stichedfile\n", argv[0]);
        return 0;
    }

    GadgetHeader H;
    GadgetParticle * P;

    //simply make two calls
    P = ReadGadgetSnapshot(argv[1], &H, 0);

    if(P == NULL)
    {
        fprintf(stderr, "Something has occurred.  bye!\n");
        return 0;
    }

    WriteGadgetSnapshotFull(argv[2], P, &H);

    return 0;
}
