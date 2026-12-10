#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "league.h"

int main(void)
{
	struct SystemState sys;
	int choice;

	srand((unsigned int)time(NULL));
	init_system_with_demo_data(&sys);

	do
	{
		printf("\n========================================\n");
		printf("   FOOTBALL LEAGUE MANAGEMENT SYSTEM\n");
		printf("========================================\n");
		printf("1. Players management (%d/%d)\n", sys.player_count, MAX_PLAYERS);
		printf("2. Teams management (%d/%d)\n", sys.team_count, MAX_TEAMS);
		printf("3. League and matches (%d/%d)\n", sys.league.match_count, MAX_MATCHES);
		printf("4. Show full system overview\n");
		printf("0. Exit\n");
		printf("Select option: ");

		if (scanf("%d", &choice) != 1)
		{
			clear_input_buffer();
			choice = -1;
			continue;
		}
		clear_input_buffer();

		switch (choice)
		{
			case 1:
				{
					menu_players(&sys);
					break;
				}
			case 2:
				{
					menu_teams(&sys);
					break;
				}
			case 3:
				{
					menu_league(&sys);
					break;
				}
			case 4:
				{
					list_players(&sys);
					list_teams(&sys);
					list_league_schedule(&sys);
					break;
				}
			case 0:
				{
					printf("Exiting system.\n");
					break;
				}
			default:
				{
					printf("Invalid option.\n");
					break;
				}
		}
	}
	while (choice != 0);

	return 0;
}
