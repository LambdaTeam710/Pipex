#include "pipex.h"

void	array_free(char	**array)
{
	int	i;

	if (array == NULL)
		return;
	i = 0;

	while (array[i] != NULL)
	{
		free(array[i]);
		i++;
	}
	free(array);
	return;
}
