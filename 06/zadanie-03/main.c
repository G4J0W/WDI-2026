#include <stdio.h>
#include <stdlib.h>

#define MIN_COORD -1000
#define MAX_COORD 1000

struct Point
{
	int x;
	int y;
};

struct Point read_point(const char *label);
int is_valid_coord(int value);
int manhattan_distance(struct Point p1, struct Point p2);

int main(void)
{
	struct Point first;
	struct Point second;
	int distance;

	first = read_point("first");
	second = read_point("second");

	distance = manhattan_distance(first, second);
	printf("\nManhattan distance: %d\n", distance);

	return 0;
}

struct Point read_point(const char *label)
{
	struct Point p;

	printf("Coordinates of %s point (%d to %d):\n", label, MIN_COORD, MAX_COORD);

	do
	{
		printf("  x: ");
		scanf("%d", &p.x);
		if (!is_valid_coord(p.x))
		{
			printf("  Bad value! Enter a value between %d and %d.\n", MIN_COORD, MAX_COORD);
		}
	}
	while (!is_valid_coord(p.x));

	do
	{
		printf("  y: ");
		scanf("%d", &p.y);
		if (!is_valid_coord(p.y))
		{
			printf("  Bad value! Enter a value between %d and %d.\n", MIN_COORD, MAX_COORD);
		}
	}
	while (!is_valid_coord(p.y));

	return p;
}

int is_valid_coord(int value)
{
	return value >= MIN_COORD && value <= MAX_COORD;
}

int manhattan_distance(struct Point p1, struct Point p2)
{
	int delta_x;
	int delta_y;

	delta_x = abs(p1.x - p2.x);
	delta_y = abs(p1.y - p2.y);

	return delta_x + delta_y;
}
