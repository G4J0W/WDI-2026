#ifndef LEAGUE_H
#define LEAGUE_H

#define MAX_PLAYERS 20
#define MAX_TEAMS 4
#define MAX_TEAM_PLAYERS 5
#define MAX_MATCHES 6
#define NAME_LEN 32
#define REASON_LEN 64
#define MIN_PLAYER_AGE 10

enum AgeCategory
{
	CAT_CADET = 0,
	CAT_JUNIOR = 1,
	CAT_SENIOR = 2
};

enum MatchStatus
{
	STATUS_SCHEDULED = 0,
	STATUS_PLAYED = 1,
	STATUS_CANCELLED = 2
};

enum MatchResult
{
	RESULT_WIN = 0,
	RESULT_LOSS = 1,
	RESULT_DRAW = 2
};

struct Player
{
	int id;
	char first_name[NAME_LEN];
	char last_name[NAME_LEN];
	int age;
	enum AgeCategory category;
	int team_id;
};

struct Team
{
	int id;
	char name[NAME_LEN];
	enum AgeCategory category;
	int player_ids[MAX_TEAM_PLAYERS];
	int player_count;
};

struct ScoreData
{
	int home_goals;
	int away_goals;
	enum MatchResult home_result;
};

union MatchDetails
{
	struct ScoreData score;
	char cancel_reason[REASON_LEN];
};

struct Match
{
	int id;
	int home_team_id;
	int away_team_id;
	enum MatchStatus status;
	union MatchDetails details;
};

struct League
{
	int is_created;
	char name[NAME_LEN];
	enum AgeCategory category;
	int team_ids[MAX_TEAMS];
	int team_count;
	struct Match matches[MAX_MATCHES];
	int match_count;
};

struct SystemState
{
	struct Player players[MAX_PLAYERS];
	int player_count;
	int next_player_id;

	struct Team teams[MAX_TEAMS];
	int team_count;
	int next_team_id;

	struct League league;
};

/* Helpers & initialization */
void clear_input_buffer(void);
void read_line(char *buffer, int max_len);
enum AgeCategory determine_category(int age);
const char *category_to_string(enum AgeCategory category);
const char *status_to_string(enum MatchStatus status);
const char *result_to_string(enum MatchResult result);
enum MatchResult calculate_home_result(int home_goals, int away_goals);
int find_player_index(const struct SystemState *sys, int player_id);
int find_team_index(const struct SystemState *sys, int team_id);
int is_team_in_league(const struct League *league, int team_id);
void init_system_with_demo_data(struct SystemState *sys);

/* Players */
void menu_players(struct SystemState *sys);
void add_player(struct SystemState *sys);
void edit_player(struct SystemState *sys);
void delete_player(struct SystemState *sys);
void list_players(const struct SystemState *sys);

/* Teams */
void menu_teams(struct SystemState *sys);
void add_team(struct SystemState *sys);
void assign_player_to_team(struct SystemState *sys);
void remove_player_from_team(struct SystemState *sys);
void list_teams(const struct SystemState *sys);

/* League & matches */
void menu_league(struct SystemState *sys);
void create_league(struct SystemState *sys);
void generate_league_schedule(struct SystemState *sys);
void add_manual_match(struct SystemState *sys);
void record_match_score(struct SystemState *sys);
void cancel_match(struct SystemState *sys);
void list_league_schedule(const struct SystemState *sys);

#endif
