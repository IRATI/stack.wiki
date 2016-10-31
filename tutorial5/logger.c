#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <signal.h>
#include <time.h>
#include <unistd.h>

#define BUF_SIZE	4096

#define ts_to_ms(a, b)				\
	(((b.tv_sec - a.tv_sec) * 1000) + ((b.tv_nsec - a.tv_nsec) / 1000000))

/* Ctrl-c handler. */
volatile sig_atomic_t stop = 0;

void handle_ctrlc(int signal) {
	printf("! CTRL-C detected; breaking the execution...\n");

	stop++;

	if(stop >= 3) {
		exit(-1);
	}
}

int main(int argc, char ** argv) {
	char buf[BUF_SIZE] = {0};
	int time = 0;
	size_t c = 0;

	struct timespec wt = {0};
	struct timespec rt = {0};

	FILE * fd = 0;
	FILE * logfd = 0;

	if(argc != 4) {
		printf("Wrong args, use: logger "
			"<file_to_log> <log_report> <time_in_us>\n");
		return 0;
	}

	/* Out for clients and servers. */
	signal(SIGINT, handle_ctrlc);

	fd = fopen(argv[1], "r");
	logfd = fopen(argv[2], "w");
	time = atoi(argv[3]);

	while(time >= 1000000) {
		wt.tv_sec++;
		time -= 1000000;
	}

	wt.tv_nsec = time * 1000;

	if(fd && logfd) {
		while(!stop) {
			fseek(fd, 0, SEEK_SET);
			c = fread(buf, 1, BUF_SIZE, fd);

			/*printf("%s", buf);*/
			fprintf(logfd, "%s", buf);

			memset(buf, 0, sizeof(size_t));
			nanosleep(&wt, &rt);
		}
	}

	fflush(logfd);
	fclose(logfd);

	fclose(fd);
	return 0;
}
