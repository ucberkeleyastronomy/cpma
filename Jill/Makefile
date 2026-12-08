EXEC = Stitch

OBJS = 	Stitch.o \
	../GadgetUtilities.o
	
INCL = 	../GadgetUtilities.h

CFLAGS = -Wall -O2

CC = g++

$(EXEC): $(OBJS)
	g++ $(CFLAGS) $(OBJS) -o $(EXEC) 

$(OBJS): $(INCL)

clean:
	rm -f $(OBJS) $(EXEC)
