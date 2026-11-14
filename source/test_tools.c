/*
Test-only (build with STEREO_TEST_TOOLS=1; GPU build: called from GL_BeginRendering, so it
saves the previous frame once its display transfer is done): when sdmc:/3ds/ctrQuake/shots/
exists, saves both eyes of the top screen every 4 seconds as shotNN.bmp (left)
and shotNNr.bmp (right), 400x240 24-bit, for checking stereo in an emulator.
*/

#ifdef STEREO_TEST_TOOLS

#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#include <3ds.h>

double Sys_FloatTime (void);

static void WriteBMP (const char *path, const u16 *fb)
{
	static unsigned char row[400 * 3];
	unsigned char hdr[54];
	int x, y, size = 400 * 240 * 3;
	FILE *f = fopen (path, "wb");

	if (!f)
		return;
	memset (hdr, 0, sizeof(hdr));
	hdr[0] = 'B'; hdr[1] = 'M';
	*(int *)(hdr + 2) = 54 + size;
	*(int *)(hdr + 10) = 54;
	*(int *)(hdr + 14) = 40;
	*(int *)(hdr + 18) = 400;
	*(int *)(hdr + 22) = 240;	// bottom-up
	*(short *)(hdr + 26) = 1;
	*(short *)(hdr + 28) = 24;
	*(int *)(hdr + 34) = size;
	fwrite (hdr, 1, 54, f);

	for (y = 239; y >= 0; y--)	// bottom row first
	{
		for (x = 0; x < 400; x++)
		{
			u16 p = fb[x*240 + (239 - y)];
			row[x*3 + 0] = (p & 0x1f) << 3;		// B
			row[x*3 + 1] = ((p >> 5) & 0x3f) << 2;	// G
			row[x*3 + 2] = (p >> 11) << 3;		// R
		}
		fwrite (row, 1, sizeof(row), f);
	}
	fclose (f);
}

void Test_DumpEyes (const u16 *left, const u16 *right, int stereo)
{
	static int	checked, enabled, count;
	static double	next;
	struct stat	st;
	char		path[64];
	double		now = Sys_FloatTime ();

	if (!checked)
	{
		checked = 1;
		enabled = stat ("sdmc:/3ds/ctrQuake/shots", &st) == 0;
		next = now + 8;		// let the map load
	}
	if (!enabled || now < next || count >= 100)
		return;
	next = now + 4;
	GSPGPU_InvalidateDataCache ((void *)left, 400 * 240 * 2);
	if (stereo)
		GSPGPU_InvalidateDataCache ((void *)right, 400 * 240 * 2);

	snprintf (path, sizeof(path), "sdmc:/3ds/ctrQuake/shots/shot%02d.bmp", count);
	WriteBMP (path, left);
	snprintf (path, sizeof(path), "sdmc:/3ds/ctrQuake/shots/shot%02dr.bmp", count);
	WriteBMP (path, stereo ? right : left);
	count++;
}

#endif
