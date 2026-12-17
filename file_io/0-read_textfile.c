#include "main.h"
/**
 * read_textfile - Reads a text file and prints it to standard output
 * @filename: Name of the file to read
 * @letters: Maximum number of bytes to read and print
 *
 * Return: Number of bytes read and printed, or 0 on failure
 */
ssize_t read_textfile(const char *filename, size_t letters)
{
	int fd;
	char *buffer;
	ssize_t bytes_read;
	ssize_t bytes_written;

	/* Return 0 if no filename is provided */
	if (filename == NULL)
		return (0);

	/* Open the file for reading only */
	fd = open(filename, O_RDONLY);
	if (fd == -1)
		return (0);

	/* Allocate a buffer of letters bytes */
	buffer = malloc(letters);
	if (buffer == NULL)
	{
		close(fd);
		return (0);
	}

	/* Read up to letters bytes from the file into the buffer */
	bytes_read = read(fd, buffer, letters);
	if (bytes_read == -1)
	{
		free(buffer);
		close(fd);
		return (0);
	}

	/* Write the bytes that were read to standard output */
	bytes_written = write(STDOUT_FILENO, buffer, bytes_read);
	/* Free the buffer and close the file */
	free(buffer);
	close(fd);

	/* Return 0 if the write failed or was incomplete */
	if (bytes_read != bytes_written)
		return (0);

	return (bytes_written);
}
