#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "league.h"

void clear_input_buffer(void)
{
	int c;
	while ((c = getchar()) != '\n' && c != EOF)
	{
	}
}

void read_line(char *buffer, int max_len)
{
	size_t len;

	if (fgets(buffer, max_len, stdin) != NULL)
	{
		len = strlen(buffer);
		if (len > 0 && buffer[len - 1] == '\n')
		{
			buffer[len - 1] = '\0';
		}
	}
	else
	{
		buffer[0] = '\0';
	}
}

enum AgeCategory determine_category(int age)
{
	if (age <= 14)
	{
		return CAT_CADET;
	}
	if (age <= 18)
	{
		return CAT_JUNIOR;
	}
	return CAT_SENIOR;
}

const char *category_to_string(enum AgeCategory category)
{
	switch (category)
	{
		case CAT_CADET:
			{
				return "TRAMPKARZ (10-14)";
			}
		case CAT_JUNIOR:
			{
				return "JUNIOR (15-18)";
			}
		case CAT_SENIOR:
			{
				return "SENIOR (19+)";
			}
		default:
			{
				return "UNKNOWN";
			}
	}
}

const char *status_to_string(enum MatchStatus status)
{
	switch (status)
	{
		case STATUS_SCHEDULED:
			{
				return "ZAPLANOWANY";
			}
		case STATUS_PLAYED:
			{
				return "ROZEGRANY";
			}
		case STATUS_CANCELLED:
			{
				return "ODWOLANY";
			}
		default:
			{
				return "UNKNOWN";
			}
	}
}

const char *result_to_string(enum MatchResult result)
{
	switch (result)
	{
		case RESULT_WIN:
			{
				return "WYGRANA";
			}
		case RESULT_LOSS:
			{
				return "PRZEGRANA";
			}
		case RESULT_DRAW:
			{
				return "REMIS";
			}
		default:
			{
				return "UNKNOWN";
			}
	}
}

enum MatchResult calculate_home_result(int home_goals, int away_goals)
{
	if (home_goals > away_goals) return RESULT_WIN;
	if (home_goals < away_goals) return RESULT_LOSS;
	return RESULT_DRAW;
}

int find_player_index(const struct SystemState *sys, int player_id)
{
	int i;

	for (i = 0; i < sys->player_count; i++)
	{
		if (sys->players[i].id == player_id) return i;
	}
	return -1;
}

int find_team_index(const struct SystemState *sys, int team_id)
{
	int i;

	for (i = 0; i < sys->team_count; i++)
	{
		if (sys->teams[i].id == team_id) return i;
	}
	return -1;
}

int is_team_in_league(const struct League *league, int team_id)
{
	int i;

	for (i = 0; i < league->team_count; i++)
	{
		if (league->team_ids[i] == team_id) return 1;
	}
	return 0;
}

void init_system_with_demo_data(struct SystemState *sys)
{
	struct Match demo_played;
	struct Match demo_cancelled;

	sys->player_count = 0;
	sys->next_player_id = 1;
	sys->team_count = 0;
	sys->next_team_id = 1;

	sys->league.is_created = 0;
	sys->league.name[0] = '\0';
	sys->league.category = CAT_SENIOR;
	sys->league.team_count = 0;
	sys->league.match_count = 0;

	/* Wstepna inicjalizacja */
	sys->players[0].id = sys->next_player_id++;
	strcpy(sys->players[0].first_name, "Robert");
	strcpy(sys->players[0].last_name, "Lewandowski");
	sys->players[0].age = 35;
	sys->players[0].category = determine_category(sys->players[0].age);
	sys->players[0].team_id = 1;
	sys->player_count = 1;

	sys->teams[0].id = sys->next_team_id++;
	strcpy(sys->teams[0].name, "Znicz Pruszkow");
	sys->teams[0].category = CAT_SENIOR;
	sys->teams[0].player_ids[0] = sys->players[0].id;
	sys->teams[0].player_count = 1;
	sys->team_count = 1;

	printf("--- INITIAL DATA (STAGE 1 & 2) ---\n");
	printf("Sample Player: [%d] %s %s, age %d, %s\n",
			sys->players[0].id,
			sys->players[0].first_name,
			sys->players[0].last_name,
			sys->players[0].age,
			category_to_string(sys->players[0].category));
	printf("Sample Team:   [%d] %s (%s), players: %d\n",
			sys->teams[0].id,
			sys->teams[0].name,
			category_to_string(sys->teams[0].category),
			sys->teams[0].player_count);

	/* Stage 2 demo: 1 played match & 1 cancelled match using union */
	demo_played.id = 101;
	demo_played.home_team_id = 1;
	demo_played.away_team_id = 2;
	demo_played.status = STATUS_PLAYED;
	demo_played.details.score.home_goals = 3;
	demo_played.details.score.away_goals = 1;
	demo_played.details.score.home_result = calculate_home_result(3, 1);

	demo_cancelled.id = 102;
	demo_cancelled.home_team_id = 1;
	demo_cancelled.away_team_id = 3;
	demo_cancelled.status = STATUS_CANCELLED;
	strcpy(demo_cancelled.details.cancel_reason, "Heavy storm and flooded pitch");

	printf("Sample Match 1: Status=%s, Score=%d:%d, HomeResult=%s\n",
			status_to_string(demo_played.status),
			demo_played.details.score.home_goals,
			demo_played.details.score.away_goals,
			result_to_string(demo_played.details.score.home_result));
	printf("Sample Match 2: Status=%s, Reason=\"%s\"\n",
			status_to_string(demo_cancelled.status),
			demo_cancelled.details.cancel_reason);
}

void menu_players(struct SystemState *sys)
{
	int choice;

	do
	{
		printf("\n--- PLAYERS MENU ---\n");
		printf("1. List all players\n");
		printf("2. Add player\n");
		printf("3. Edit player\n");
		printf("4. Delete player\n");
		printf("0. Back\n");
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
					list_players(sys);
					break;
				}
			case 2:
				{
					add_player(sys);
					break;
				}
			case 3:
				{
					edit_player(sys);
					break;
				}
			case 4:
				{
					delete_player(sys);
					break;
				}
			case 0:
				{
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
}

void add_player(struct SystemState *sys)
{
	struct Player p;

	if (sys->player_count >= MAX_PLAYERS)
	{
		printf("Error: Maximum limit of %d players reached.\n", MAX_PLAYERS);
		return;
	}

	p.id = sys->next_player_id++;
	p.team_id = -1;

	printf("First name: ");
	read_line(p.first_name, NAME_LEN);

	printf("Last name: ");
	read_line(p.last_name, NAME_LEN);

	printf("Age (minimum %d): ", MIN_PLAYER_AGE);
	if (scanf("%d", &p.age) != 1 || p.age < MIN_PLAYER_AGE)
	{
		clear_input_buffer();
		printf("Error: Invalid age (must be at least %d).\n", MIN_PLAYER_AGE);
		return;
	}
	clear_input_buffer();

	p.category = determine_category(p.age);
	sys->players[sys->player_count] = p;
	sys->player_count++;

	printf("Added player ID %d (%s).\n", p.id, category_to_string(p.category));
}

void edit_player(struct SystemState *sys)
{
	int id;
	int idx;
	int new_age;
	enum AgeCategory new_cat;

	list_players(sys);
	if (sys->player_count == 0)
	{
		return;
	}

	printf("Enter player ID to edit: ");
	if (scanf("%d", &id) != 1)
	{
		clear_input_buffer();
		printf("Invalid ID.\n");
		return;
	}
	clear_input_buffer();

	idx = find_player_index(sys, id);
	if (idx == -1)
	{
		printf("Player not found.\n");
		return;
	}

	printf("New first name (current: %s): ", sys->players[idx].first_name);
	read_line(sys->players[idx].first_name, NAME_LEN);

	printf("New last name (current: %s): ", sys->players[idx].last_name);
	read_line(sys->players[idx].last_name, NAME_LEN);

	printf("New age (current: %d): ", sys->players[idx].age);
	if (scanf("%d", &new_age) != 1 || new_age < MIN_PLAYER_AGE)
	{
		clear_input_buffer();
		printf("Invalid age. Edit aborted.\n");
		return;
	}
	clear_input_buffer();

	new_cat = determine_category(new_age);
	if (sys->players[idx].team_id != -1 && new_cat != sys->players[idx].category)
	{
		printf("Error: Cannot change age category while player is assigned to a team.\n");
		return;
	}

	sys->players[idx].age = new_age;
	sys->players[idx].category = new_cat;
	printf("Player updated.\n");
}

void delete_player(struct SystemState *sys)
{
	int id;
	int idx;
	int i;

	list_players(sys);
	if (sys->player_count == 0)
	{
		return;
	}

	printf("Enter player ID to delete: ");
	if (scanf("%d", &id) != 1)
	{
		clear_input_buffer();
		printf("Invalid ID.\n");
		return;
	}
	clear_input_buffer();

	idx = find_player_index(sys, id);
	if (idx == -1)
	{
		printf("Player not found.\n");
		return;
	}

	if (sys->players[idx].team_id != -1)
	{
		printf("Error: Player is assigned to team ID %d. Remove from team first.\n",
				sys->players[idx].team_id);
		return;
	}

	for (i = idx; i < sys->player_count - 1; i++)
	{
		sys->players[i] = sys->players[i + 1];
	}
	sys->player_count--;
	printf("Player deleted.\n");
}

void list_players(const struct SystemState *sys)
{
	int i;
	int team_idx;

	printf("\n--- PLAYERS LIST (%d/%d) ---\n", sys->player_count, MAX_PLAYERS);
	if (sys->player_count == 0)
	{
		printf("No players registered.\n");
		return;
	}

	for (i = 0; i < sys->player_count; i++)
	{
		printf("ID: %-2d | %-12s %-14s | Age: %-2d | %-17s | Team: ",
				sys->players[i].id,
				sys->players[i].first_name,
				sys->players[i].last_name,
				sys->players[i].age,
				category_to_string(sys->players[i].category));

		if (sys->players[i].team_id == -1)
		{
			printf("None\n");
		}
		else
		{
			team_idx = find_team_index(sys, sys->players[i].team_id);
			if (team_idx != -1)
			{
				printf("%s (ID %d)\n", sys->teams[team_idx].name, sys->teams[team_idx].id);
			}
			else
			{
				printf("ID %d\n", sys->players[i].team_id);
			}
		}
	}
}

void menu_teams(struct SystemState *sys)
{
	int choice;

	do
	{
		printf("\n--- TEAMS MENU ---\n");
		printf("1. List all teams\n");
		printf("2. Create team\n");
		printf("3. Assign player to team\n");
		printf("4. Remove player from team\n");
		printf("0. Back\n");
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
					list_teams(sys);
					break;
				}
			case 2:
				{
					add_team(sys);
					break;
				}
			case 3:
				{
					assign_player_to_team(sys);
					break;
				}
			case 4:
				{
					remove_player_from_team(sys);
					break;
				}
			case 0:
				{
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
}

void add_team(struct SystemState *sys)
{
	struct Team t;
	int cat_choice;

	if (sys->team_count >= MAX_TEAMS)
	{
		printf("Error: Maximum limit of %d teams reached.\n", MAX_TEAMS);
		return;
	}

	t.id = sys->next_team_id++;
	t.player_count = 0;

	printf("Team name: ");
	read_line(t.name, NAME_LEN);

	printf("Select category (0 = TRAMPKARZ, 1 = JUNIOR, 2 = SENIOR): ");
	if (scanf("%d", &cat_choice) != 1 || cat_choice < 0 || cat_choice > 2)
	{
		clear_input_buffer();
		printf("Error: Invalid category.\n");
		return;
	}
	clear_input_buffer();

	t.category = (enum AgeCategory)cat_choice;
	sys->teams[sys->team_count] = t;
	sys->team_count++;

	printf("Team '%s' created with ID %d.\n", t.name, t.id);
}

void assign_player_to_team(struct SystemState *sys)
{
	int team_id;
	int player_id;
	int t_idx;
	int p_idx;

	list_teams(sys);
	list_players(sys);

	printf("Enter team ID: ");
	if (scanf("%d", &team_id) != 1)
	{
		clear_input_buffer();
		return;
	}
	printf("Enter player ID: ");
	if (scanf("%d", &player_id) != 1)
	{
		clear_input_buffer();
		return;
	}
	clear_input_buffer();

	t_idx = find_team_index(sys, team_id);
	p_idx = find_player_index(sys, player_id);

	if (t_idx == -1 || p_idx == -1)
	{
		printf("Error: Team or player not found.\n");
		return;
	}
	if (sys->players[p_idx].team_id != -1)
	{
		printf("Error: Player already belongs to a team (ID %d).\n", sys->players[p_idx].team_id);
		return;
	}
	if (sys->teams[t_idx].player_count >= MAX_TEAM_PLAYERS)
	{
		printf("Error: Team already has maximum %d players.\n", MAX_TEAM_PLAYERS);
		return;
	}
	if (sys->players[p_idx].category != sys->teams[t_idx].category)
	{
		printf("Error: Category mismatch (%s vs %s).\n",
				category_to_string(sys->players[p_idx].category),
				category_to_string(sys->teams[t_idx].category));
		return;
	}

	sys->teams[t_idx].player_ids[sys->teams[t_idx].player_count] = player_id;
	sys->teams[t_idx].player_count++;
	sys->players[p_idx].team_id = team_id;

	printf("Player assigned to team.\n");
}

void remove_player_from_team(struct SystemState *sys)
{
	int team_id;
	int player_id;
	int t_idx;
	int p_idx;
	int pos;
	int i;

	list_teams(sys);
	printf("Enter team ID: ");
	if (scanf("%d", &team_id) != 1)
	{
		clear_input_buffer();
		return;
	}
	printf("Enter player ID to remove: ");
	if (scanf("%d", &player_id) != 1)
	{
		clear_input_buffer();
		return;
	}
	clear_input_buffer();

	t_idx = find_team_index(sys, team_id);
	p_idx = find_player_index(sys, player_id);

	if (t_idx == -1 || p_idx == -1)
	{
		printf("Error: Team or player not found.\n");
		return;
	}

	pos = -1;
	for (i = 0; i < sys->teams[t_idx].player_count; i++)
	{
		if (sys->teams[t_idx].player_ids[i] == player_id)
		{
			pos = i;
			break;
		}
	}

	if (pos == -1)
	{
		printf("Error: Player is not in this team.\n");
		return;
	}

	for (i = pos; i < sys->teams[t_idx].player_count - 1; i++)
	{
		sys->teams[t_idx].player_ids[i] = sys->teams[t_idx].player_ids[i + 1];
	}
	sys->teams[t_idx].player_count--;
	sys->players[p_idx].team_id = -1;

	printf("Player removed from team.\n");
}

void list_teams(const struct SystemState *sys)
{
	int i;
	int j;
	int p_idx;

	printf("\n--- TEAMS LIST (%d/%d) ---\n", sys->team_count, MAX_TEAMS);
	if (sys->team_count == 0)
	{
		printf("No teams created.\n");
		return;
	}

	for (i = 0; i < sys->team_count; i++)
	{
		printf("ID: %-2d | %-16s | %-17s | Squad (%d/%d): ",
				sys->teams[i].id,
				sys->teams[i].name,
				category_to_string(sys->teams[i].category),
				sys->teams[i].player_count,
				MAX_TEAM_PLAYERS);

		if (sys->teams[i].player_count == 0)
		{
			printf("Empty");
		}
		else
		{
			for (j = 0; j < sys->teams[i].player_count; j++)
			{
				p_idx = find_player_index(sys, sys->teams[i].player_ids[j]);
				if (p_idx != -1)
				{
					printf("%s %s (ID %d)",
							sys->players[p_idx].first_name,
							sys->players[p_idx].last_name,
							sys->players[p_idx].id);
					if (j < sys->teams[i].player_count - 1)
					{
						printf(", ");
					}
				}
			}
		}
		printf("\n");
	}
}

void menu_league(struct SystemState *sys)
{
	int choice;

	do
	{
		printf("\n--- LEAGUE & MATCHES MENU ---\n");
		printf("1. Create league (select category & enroll matching teams)\n");
		printf("2. Generate round-robin matches (random order)\n");
		printf("3. Add single match manually\n");
		printf("4. Record match score\n");
		printf("5. Cancel match with reason\n");
		printf("6. Show league schedule and results\n");
		printf("0. Back\n");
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
					create_league(sys);
					break;
				}
			case 2:
				{
					generate_league_schedule(sys);
					break;
				}
			case 3:
				{
					add_manual_match(sys);
					break;
				}
			case 4:
				{
					record_match_score(sys);
					break;
				}
			case 5:
				{
					cancel_match(sys);
					break;
				}
			case 6:
				{
					list_league_schedule(sys);
					break;
				}
			case 0:
				{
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
}

void create_league(struct SystemState *sys)
{
	int cat_choice;
	int i;

	printf("League name: ");
	read_line(sys->league.name, NAME_LEN);

	printf("Select league category (0 = TRAMPKARZ, 1 = JUNIOR, 2 = SENIOR): ");
	if (scanf("%d", &cat_choice) != 1 || cat_choice < 0 || cat_choice > 2)
	{
		clear_input_buffer();
		printf("Error: Invalid category.\n");
		return;
	}
	clear_input_buffer();

	sys->league.is_created = 1;
	sys->league.category = (enum AgeCategory)cat_choice;
	sys->league.team_count = 0;
	sys->league.match_count = 0;

	for (i = 0; i < sys->team_count; i++)
	{
		if (sys->teams[i].category == sys->league.category)
		{
			sys->league.team_ids[sys->league.team_count] = sys->teams[i].id;
			sys->league.team_count++;
		}
	}

	printf("League '%s' (%s) created with %d matching teams.\n",
			sys->league.name,
			category_to_string(sys->league.category),
			sys->league.team_count);
}

void generate_league_schedule(struct SystemState *sys)
{
	int i;
	int j;
	int idx;
	int r;
	struct Match temp;

	if (!sys->league.is_created)
	{
		printf("Error: Create the league first.\n");
		return;
	}
	if (sys->league.team_count < 2)
	{
		printf("Error: At least 2 teams in the league category are required.\n");
		return;
	}

	idx = 0;
	for (i = 0; i < sys->league.team_count; i++)
	{
		for (j = i + 1; j < sys->league.team_count; j++)
		{
			if (idx >= MAX_MATCHES)
			{
				break;
			}
			sys->league.matches[idx].id = idx + 1;
			sys->league.matches[idx].home_team_id = sys->league.team_ids[i];
			sys->league.matches[idx].away_team_id = sys->league.team_ids[j];
			sys->league.matches[idx].status = STATUS_SCHEDULED;
			idx++;
		}
	}
	sys->league.match_count = idx;

	/* Fisher-Yates shuffle using rand() */
	for (i = sys->league.match_count - 1; i > 0; i--)
	{
		r = rand() % (i + 1);
		temp = sys->league.matches[i];
		sys->league.matches[i] = sys->league.matches[r];
		sys->league.matches[r] = temp;
	}

	for (i = 0; i < sys->league.match_count; i++)
	{
		sys->league.matches[i].id = i + 1;
	}

	printf("Generated and shuffled %d matches.\n", sys->league.match_count);
}

void add_manual_match(struct SystemState *sys)
{
	int home_id;
	int away_id;
	int i;
	struct Match m;

	if (!sys->league.is_created)
	{
		printf("Error: Create the league first.\n");
		return;
	}
	if (sys->league.match_count >= MAX_MATCHES)
	{
		printf("Error: Maximum limit of %d matches reached.\n", MAX_MATCHES);
		return;
	}

	list_teams(sys);
	printf("Enter first (home) team ID: ");
	if (scanf("%d", &home_id) != 1)
	{
		clear_input_buffer();
		return;
	}
	printf("Enter second (away) team ID: ");
	if (scanf("%d", &away_id) != 1)
	{
		clear_input_buffer();
		return;
	}
	clear_input_buffer();

	if (home_id == away_id)
	{
		printf("Error: A team cannot play against itself.\n");
		return;
	}
	if (!is_team_in_league(&sys->league, home_id) || !is_team_in_league(&sys->league, away_id))
	{
		printf("Error: Both teams must belong to the league (%s).\n",
				category_to_string(sys->league.category));
		return;
	}

	for (i = 0; i < sys->league.match_count; i++)
	{
		if ((sys->league.matches[i].home_team_id == home_id && sys->league.matches[i].away_team_id == away_id) ||
				(sys->league.matches[i].home_team_id == away_id && sys->league.matches[i].away_team_id == home_id))
		{
			printf("Error: A match between these two teams already exists.\n");
			return;
		}
	}

	m.id = sys->league.match_count + 1;
	m.home_team_id = home_id;
	m.away_team_id = away_id;
	m.status = STATUS_SCHEDULED;

	sys->league.matches[sys->league.match_count] = m;
	sys->league.match_count++;

	printf("Match ID %d scheduled.\n", m.id);
}

void record_match_score(struct SystemState *sys)
{
	int match_id;
	int idx;
	int i;
	int g1;
	int g2;

	list_league_schedule(sys);
	if (sys->league.match_count == 0)
	{
		return;
	}

	printf("Enter match ID to record score: ");
	if (scanf("%d", &match_id) != 1)
	{
		clear_input_buffer();
		return;
	}
	clear_input_buffer();

	idx = -1;
	for (i = 0; i < sys->league.match_count; i++)
	{
		if (sys->league.matches[i].id == match_id)
		{
			idx = i;
			break;
		}
	}

	if (idx == -1)
	{
		printf("Match not found.\n");
		return;
	}
	if (sys->league.matches[idx].status != STATUS_SCHEDULED)
	{
		printf("Error: Match already has a final status (%s).\n",
				status_to_string(sys->league.matches[idx].status));
		return;
	}

	printf("Goals for first team: ");
	if (scanf("%d", &g1) != 1 || g1 < 0)
	{
		clear_input_buffer();
		printf("Invalid goal count.\n");
		return;
	}
	printf("Goals for second team: ");
	if (scanf("%d", &g2) != 1 || g2 < 0)
	{
		clear_input_buffer();
		printf("Invalid goal count.\n");
		return;
	}
	clear_input_buffer();

	sys->league.matches[idx].status = STATUS_PLAYED;
	sys->league.matches[idx].details.score.home_goals = g1;
	sys->league.matches[idx].details.score.away_goals = g2;
	sys->league.matches[idx].details.score.home_result = calculate_home_result(g1, g2);

	printf("Score saved. First team result: %s.\n",
			result_to_string(sys->league.matches[idx].details.score.home_result));
}

void cancel_match(struct SystemState *sys)
{
	int match_id;
	int idx;
	int i;

	list_league_schedule(sys);
	if (sys->league.match_count == 0)
	{
		return;
	}

	printf("Enter match ID to cancel: ");
	if (scanf("%d", &match_id) != 1)
	{
		clear_input_buffer();
		return;
	}
	clear_input_buffer();

	idx = -1;
	for (i = 0; i < sys->league.match_count; i++)
	{
		if (sys->league.matches[i].id == match_id)
		{
			idx = i;
			break;
		}
	}

	if (idx == -1)
	{
		printf("Match not found.\n");
		return;
	}
	if (sys->league.matches[idx].status != STATUS_SCHEDULED)
	{
		printf("Error: Match already has a final status (%s).\n",
				status_to_string(sys->league.matches[idx].status));
		return;
	}

	sys->league.matches[idx].status = STATUS_CANCELLED;
	printf("Enter cancellation reason: ");
	read_line(sys->league.matches[idx].details.cancel_reason, REASON_LEN);

	printf("Match ID %d cancelled.\n", match_id);
}

void list_league_schedule(const struct SystemState *sys)
{
	int i;
	int h_idx;
	int a_idx;
	const char *home_name;
	const char *away_name;

	printf("\n--- LEAGUE SCHEDULE & RESULTS ---\n");
	if (!sys->league.is_created)
	{
		printf("No league created yet.\n");
		return;
	}

	printf("League: %s | Category: %s | Enrolled teams: %d\n",
			sys->league.name,
			category_to_string(sys->league.category),
			sys->league.team_count);

	if (sys->league.match_count == 0)
	{
		printf("No matches in schedule.\n");
		return;
	}

	for (i = 0; i < sys->league.match_count; i++)
	{
		h_idx = find_team_index(sys, sys->league.matches[i].home_team_id);
		a_idx = find_team_index(sys, sys->league.matches[i].away_team_id);

		home_name = (h_idx != -1) ? sys->teams[h_idx].name : "Unknown";
		away_name = (a_idx != -1) ? sys->teams[a_idx].name : "Unknown";

		printf("Match #%-2d | %-15s vs %-15s | %-11s | ",
				sys->league.matches[i].id,
				home_name,
				away_name,
				status_to_string(sys->league.matches[i].status));

		if (sys->league.matches[i].status == STATUS_PLAYED)
		{
			printf("Score %d:%d (1st team: %s)\n",
					sys->league.matches[i].details.score.home_goals,
					sys->league.matches[i].details.score.away_goals,
					result_to_string(sys->league.matches[i].details.score.home_result));
		}
		else if (sys->league.matches[i].status == STATUS_CANCELLED)
		{
			printf("Reason: %s\n", sys->league.matches[i].details.cancel_reason);
		}
		else
		{
			printf("Awaiting result\n");
		}
	}
}
