#include "main.h"

/**
 * create_file - Creates a file and writes text to it
 * @filename: Name of the file to create
 * @text_content: String to write to the file
 *
 * Return: 1 on success, or -1 on failure
 */
int create_file(const char *filename, char *text_content)
{
	int fd;
	size_t len;
	ssize_t bytes_written;

	/* Return -1 if no filename is provided */
	if (filename == NULL)
		return (-1);

	/* Open for writing, create if missing, empty if it exists */
	fd = open(filename, O_WRONLY | O_CREAT | O_TRUNC, 0600);
	if (fd == -1)
		return (-1);

	/* If there is no text, close the file and return success */
	if (text_content == NULL)
	{
		close(fd);
		return (1);
	}
	/* Count the characters in text_content, excluding '\0' */
	len = 0;
	while (text_content[len] != '\0')
		len++;

	/* Write the text to the file, then close it */
	bytes_written = write(fd, text_content, len);
	close(fd);

	/* Return -1 if the write failed or was incomplete */
	if (bytes_written != (ssize_t)len)
		return (-1);

	return (1);
}
