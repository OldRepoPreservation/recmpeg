/* 
 *    recmpeg.c
 *
 *	Copyright (C) Vivien Chappelier - 2001
 *
 *  This file is part of recmpeg, a free MPEG encoder based on libfame.
 *	
 *  recmpeg is free software; you can redistribute it and/or modify
 *  it under the terms of the GNU General Public License as published by
 *  the Free Software Foundation; either version 2, or (at your option)
 *  any later version.
 *   
 *  recmpeg is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *  GNU General Public License for more details.
 *   
 *  You should have received a copy of the GNU General Public License
 *  along with GNU Make; see the file COPYING.  If not, write to
 *  the Free Software Foundation, 675 Mass Ave, Cambridge, MA 02139, USA. 
 *
 */
#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <fame.h>

#include <getopt.h>

#define DEFAULT_BUFFER_SIZE 1024*1024

/*
 * parse command line
 */
int parse(int argc, char *argv[],
	  fame_parameters_t *p,
	  int *buffer_size,
	  FILE **ofile,
	  FILE **ifile,
	  FILE **sfile)
{
  int index = -1;
  int c;
  /* options */
#ifdef _GNU_SOURCE
  const struct option longopts[]={
    {"picture",1,0,'p'}, /* picture size: widthxheight or CIF,SIF,QCIF */
    {"coding",1,0,'c'},  /* coding sequence: for example "IBBPBBPBB"   */
    {"quality",1,0,'q'}, /* quality: percentage of video quality */
    {"buffer",1,0,'b'},  /* buffer size: in bytes, K for kilo, M for mega */
    {"alpha",1,0,'a'},   /* shape quality: percentage of shape accuracy */
    {"search",1,0,'s'},  /* search range: motion estimation range */
    {"fps",1,0,'f'},     /* framerate: floating point number of frames/sec */
    {"refresh",1,0,'r'}, /* refresh: number of frames before a new sequence */
    {"options",1,0,'o'}, /* options: intra_only, lossless_shape */
    {"profile",1,0,'P'}, /* profile name: name of the profile to use */
    {"verbose",0,0,'v'}, /* verbose: when set, print messages */
    {"help",0,0,'h'},    /* help: display help message */
    {0,0,0,0}
  };
#endif
  const char * shortopts = "p:c:q:b:a:s:f:r:o:P:vh";

#ifdef _GNU_SOURCE
  while((c = getopt_long(argc,argv,shortopts,longopts,&index)) != -1)
#else
  while((c = getopt(argc,argv,shortopts)) != -1)
#endif
  {
    switch(c) 
    {
      case 'p':
	/* picture size: widthxheight or CIF,SIF,QCIF,QSIF */
	if(!strcmp("CIF", optarg)) {
	  p->width = 352;
	  p->height = 288;
	} else 
	if(!strcmp("SIF", optarg)) {
	  p->width = 352;
	  p->height = 240;
	} else
	if(!strcmp("QCIF", optarg)) {
	  p->width = 176;
	  p->height = 144;
	} else 
	if(strchr(optarg, 'x')) {
	  p->width = atoi(optarg);
	  p->height = atoi(strchr(optarg, 'x')+1);
	} else {
	  return(index);
	}
      break;

      /* coding sequence: for example "IBBPBBPBB"   */
      case 'c':
	p->coding = optarg;
      break;

      /* quality percentage */
      case 'q':
	p->quality = atoi(optarg);
      break;

      /* buffer size: in bytes, K for kilo, M for mega */
      case 'b':
	*buffer_size = atoi(optarg);
	if(optarg[strlen(optarg)-1] == 'K' ||
	   optarg[strlen(optarg)-1] == 'k')
	  *buffer_size *= 1024;
	if(optarg[strlen(optarg)-1] == 'M' ||
	   optarg[strlen(optarg)-1] == 'm')
	  *buffer_size *= 1024*1024;
      break;

      /* shape quality percentage */
      case 'a':
	p->shape_quality = atoi(optarg);
      break;

      /* search range: motion estimation range */
      case 's':
	p->search_range = atoi(optarg);
      break;

      /* framerate: floating point number of frames/sec */
      case 'f':
	p->frame_rate = atof(optarg);
      break;

      /* refresh: number of frames before a new sequence */
      case 'r':
	p->frames_per_sequence = atoi(optarg);
      break;

      /* profile name: name of the profile to use */
      case 'P':
	p->profile = optarg;
      break;

      /* verbose: when set, print messages */
      case 'v':
	p->verbose = 1;
      break;

      /* help */
      case 'h':
	return(-1);
      break;

      default: 
	return(index);
    }
  }

  /* output file */
  if(argc >= optind+1) {
    *ofile = fopen(argv[optind+0], "wb");
    if(*ofile == NULL) {
      char error[256];
      sprintf(error, "Error opening %s for writing", argv[optind+0]);
      perror(error);
      exit(1);
    }
  }

  /* input file */
  if(argc >= optind+2) {
    *ifile = fopen(argv[optind+1], "rb");
    if(*ifile == NULL) {
      char error[256];
      sprintf(error, "Error opening %s for reading", argv[optind+1]);
      perror(error);
      exit(1);
    }
  }
  /* shape file */
  if(argc >= optind+3) {
    *sfile = fopen(argv[optind+2], "rb");
    if(*sfile == NULL) {
      char error[256];
      sprintf(error, "Error opening %s for reading", argv[optind+2]);
      perror(error);
      exit(1);
    }
  }

  return(0);
}

void usage(char const *name)
{
  fprintf(stderr, "usage: %s options [output [input [mask]]]\n", name);
  fprintf(stderr, "options are\n");
  fprintf(stderr, "\t%s\t%s\n",
	  "-p --picture",
	  "picture size: widthxheight or CIF,SIF,QCIF");
  fprintf(stderr, "\t%s\t%s\n",
	  "-c --coding",
	  "coding sequence: for example \"IBBPBBPBB\"");
  fprintf(stderr, "\t%s\t%s\n",
	  "-q --quality",
	  "quality: percentage of video quality");
  fprintf(stderr, "\t%s\t%s\n",
          "-b --buffer",
	  "buffer size: in bytes, K for kilo, M for mega");
  fprintf(stderr, "\t%s\t%s\n",
          "-a --alpha",
	  "shape quality: percentage of shape accuracy");
  fprintf(stderr, "\t%s\t%s\n",
	  "-s --search",
	  "search range: motion estimation range");
  fprintf(stderr, "\t%s\t%s\n",
	  "-f --fps",
	  "framerate: floating point number of frames/sec");
  fprintf(stderr, "\t%s\t%s\n",
	  "-r --refresh",
	  "number of frames before a new sequence");
  fprintf(stderr, "\t%s\t%s\n",
	  "-P --profile",
	  "profile: name of the profile to use");
  fprintf(stderr, "\t%s\t%s\n",
	  "-v --verbose",
	  "verbose: when set, print messages");
  fprintf(stderr, "\t%s\t%s\n",
	  "-h --help",
	  "display this message");

  exit(1);
}

int main(int argc, char *argv[])
{
  fame_parameters_t fp = FAME_PARAMETERS_INITIALIZER;
  fame_context_t *fc;
  fame_yuv_t yuv;
  unsigned char *buffer;
  unsigned char *shape;
  int width, height;
  int length, size;
  FILE * ifile, * ofile, * sfile;
  int frame = 0;

  /* default to CIF */
  fp.width = 352;
  fp.height = 288;

  /* default files */
  ifile = stdin;
  ofile = stdout;
  sfile = NULL;

  /* default buffer size */
  size = DEFAULT_BUFFER_SIZE;

  /* turn off verbose mode */
  fp.verbose = 0;

  /* parse command line */
  if(parse(argc, argv, &fp, &size, &ofile, &ifile, &sfile))
    usage(argv[0]);

  yuv.y = (unsigned char *) malloc(fp.width*fp.height*12/8);
  yuv.u = yuv.y + fp.width*fp.height;
  yuv.v = yuv.u + fp.width*fp.height/4;
  shape = (unsigned char *) malloc(fp.width*fp.height);
  buffer = (unsigned char *) malloc(size);

  fc = fame_open(&fp, buffer, size);

  do {
    if(fread(yuv.y, fp.width*fp.height, 1, ifile) <= 0) break;
    if(fread(yuv.u, fp.width*fp.height/4, 1, ifile) <= 0) break;
    if(fread(yuv.v, fp.width*fp.height/4, 1, ifile) <= 0) break;
    if(sfile) {
      if(fread(shape, fp.width*fp.height, 1, sfile) <= 0) break;
      length = fame_encode_frame(fc, &yuv, shape);
    } else
      length = fame_encode_frame(fc, &yuv, NULL);

    if(fwrite(buffer, length, 1, ofile) <= 0) break;
    frame++;

  } while(1);

  length = fame_close(fc);
  fwrite(buffer, length, 1, ofile);

  free(yuv.y);
  free(buffer);
  
  if(ifile != stdin) fclose(ifile);
  if(ofile != stdout) fclose(ofile);
  if(sfile != NULL) fclose(sfile);

  fprintf(stderr, "encoded %d frames\n", frame);

  return(0);
}
