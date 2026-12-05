/* Parses and validates a map without opening any window.                    */
/* Exit status: 0 when the map is valid, 1 (with "Error") when it is not.     */

#include "so_long.h"

int	main(int argc, char **argv)
{
	t_game	game;

	ft_bzero(&game, sizeof(game));
	if (argc != 2)
		error_exit(&game, "Usage: check_map <map.ber>");
	parse_map(&game, argv[1]);
	validate_map(&game);
	cleanup(&game);
	return (0);
}
