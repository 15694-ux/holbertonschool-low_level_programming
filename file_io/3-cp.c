#include "main.h"

/**
 * close_file - closes a file descriptor and checks for errors
 * @fd: file descriptor to close
 *
 * Return: nothing
 */
void close_file(int fd)
{
	/* close returns -1 on failure */
	if (close(fd) == -1)
	{
		dprintf(STDERR_FILENO, "Error: Can't close fd %d\n", fd);
		exit(100);
	}
}

/**
 * copy_file - copies data from a source file to a destination file
 * @fd_from: source file descriptor
 * @fd_to: destination file descriptor
 * @file_from: name of the source file
 * @file_to: name of the destination file
 *
 * Return: nothing
 */
void copy_file(int fd_from, int fd_to, char *file_from, char *file_to)
{
	ssize_t bytes_read, bytes_written;
	char buffer[1024];

	/* read the first chunk from the source file */
	bytes_read = read(fd_from, buffer, 1024);
	/* repeat while read returns at least one byte */
	while (bytes_read > 0)
	{
		/* write the bytes that were read to the destination */
		bytes_written = write(fd_to, buffer, bytes_read);
		/* exit with 99 if the write failed or was incomplete */
		if (bytes_read != bytes_written)
		{
			dprintf(STDERR_FILENO, "Error: Can't write to %s\n",
				file_to);
			exit(99);
		}
		/* read the next chunk */
		bytes_read = read(fd_from, buffer, 1024);
	}
	/* exit with 98 if read failed */
	if (bytes_read == -1)
	{
		dprintf(STDERR_FILENO, "Error: Can't read from file %s\n",
			file_from);
		exit(98);
	}
}

/**
 * main - copies the contents of one file to another
 * @argc: number of command-line arguments
 * @argv: array of command-line arguments
 *
 * Return: 0 on success; exits with code 97, 98, 99 or 100 on failure
 */
int main(int argc, char *argv[])
{
	int fd_from, fd_to;

	/* require the program name, a source and a destination */
	if (argc != 3)
	{
		dprintf(STDERR_FILENO, "Usage: cp file_from file_to\n");
		exit(97);
	}
	/* open the source file for reading only */
	fd_from = open(argv[1], O_RDONLY);
	if (fd_from == -1)
	{
		dprintf(STDERR_FILENO, "Error: Can't read from file %s\n",
			argv[1]);
		exit(98);
	}
	/* open the destination, creating or emptying it */
	fd_to = open(argv[2], O_CREAT | O_WRONLY | O_TRUNC, 0664);
	if (fd_to == -1)
	{
		dprintf(STDERR_FILENO, "Error: Can't write to %s\n", argv[2]);
		exit(99);
	}
	/* copy the data, then close both files */
	copy_file(fd_from, fd_to, argv[1], argv[2]);
	close_file(fd_from);
	close_file(fd_to);
	return (0);
}
