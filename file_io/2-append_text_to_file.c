#include "main.h"

/**
 * append_text_to_file - appends text to the end of a file
 * @filename: name of the file to append to
 * @text_content: string to append to the file
 *
 * Return: 1 on success, or -1 on failure
 */
int append_text_to_file(const char *filename, char *text_content)
{
	int fd;
	size_t len;
	ssize_t bytes_written;

	/* return -1 if no filename is provided */
	if (filename == NULL)
		return (-1);

	/* open for writing at the end; the file is not created if missing */
	fd = open(filename, O_WRONLY | O_APPEND);
	if (fd == -1)
		return (-1);
	/* if there is no text, close the file and return success */
	if (text_content == NULL)
	{
		close(fd);
		return (1);
	}

	len = 0;
	while (text_content[len] != '\0')
		len = len + 1;
	/* append the text to the file, then close it */
	bytes_written = write(fd, text_content, len);
	close(fd);

	if (bytes_written == -1 || (size_t)bytes_written != len)
		return (-1);

	return (1);
}
