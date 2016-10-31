#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <signal.h>
#include <time.h>

#include <sys/syscall.h>
#include <sys/time.h>

#define RINA_PREFIX		"rping"
#include "rinaw.h"

#define BUF_SIZE		1024
#define SMA_POINTS		5

/* Code for ping test. */
#define PING_TEST 		0x0
#define PING_PACKET_SIZE	64

/* Code for flood test. */
#define FLOOD_TEST 		0x1

/* Code for intermittent test. */
#define INT_TEST 		0x2

/* Must check the ordering of the sequence number at server side. */
#define SEQ_TEST 		0x3

/* Just send PDU with different sizes. */
#define PDU_TEST 		0x4

/* File test has started officially. */
#define FILE_TEST_START 	0x5

/* Send a file using this utility. */
#define FILE_TEST 		0x6

/* File test has finished officially. */
#define FILE_TEST_END 		0x7

#define ts_to_s(a, b)				\
	(((b.tv_sec - a.tv_sec) * 1) + ((b.tv_nsec - a.tv_nsec) / 1000000000))

#define ts_to_ms(a, b)				\
	(((b.tv_sec - a.tv_sec) * 1000) + ((b.tv_nsec - a.tv_nsec) / 1000000))

#define ts_to_us(a, b)				\
	(((b.tv_sec - a.tv_sec) * 1000000) + ((b.tv_nsec - a.tv_nsec) / 1000))

/* Unreliable default QoS cube with avg bandwidth set. */
#define qos_unreliable_avg(x, a) 		\
	x.averageBandwidth = a;			\
	x.averageSDUBandwidth = 0;		\
	x.delay = 0;				\
	x.jitter = 0;				\
	x.maxAllowableGap = -1;			\
	x.maxSDUsize = 0;			\
	x.orderedDelivery = 0;			\
	x.partialDelivery = 0;			\
	x.peakBandwidthDuration = 0;		\
	x.peakSDUBandwidthDuration = 0;		\
	x.undetectedBitErrorRate = 0

/* Name for this AE. */
static char * ae_name = 0;
/* Instance for this AE. */
static char * ae_inst = 0;
/* DIF name. */
static char * ae_dif = 0;
/* Name for destination AE. */
static char * dst_ae_name = 0;
/* Instance for destination AE. */
static char * dst_ae_inst = 0;
/* 1 if this instance is a server one. */
static int is_server = 0;
/* Report the log in ms. */
static int report_time = 1000;
/* Async reads? */
static int async_read = 0;

#define CTRLC_TRIPLE_FAULT	3
/* Ctrl-c handler. */
volatile sig_atomic_t ctrlc = 0;
/* Invoked ctrl-c on this program. */
unsigned int ctrl_i = 0;

/*
 * Procedure prototypes:
 */

/* Serve a flow. */
void * serveAP(void * args);

/* Send a single ping request and then wait for answer. */
int single_ping(int port, int expire, char * buf, unsigned int size);

/* Generic purpose test.*/
void the_test(
	int seconds,
	int pause,
	int activity,
	int avgBw,
	int size,
	char test);

/*
 * Procedures...
 */

void file_test(char * path) {
	int p = 0;
	int c = 0; /* Count of bytes. */
	int res = 0;

	char buf[1024] = {0};
	int rnd = 0;

	struct timespec s = {0};
	struct timespec e = {0};

	FILE * ftr = 0; /* File to read... */

	struct rina_qos q;

	/* Format to default unreliable qos for now.*/
	qos_reliable_default(q);

	ftr = fopen(path, "rb");

	if(!ftr) {
		printf("Can't open the file %s!\n", path);
		return;
	}

	p = rina_request_flow(ae_name, ae_inst, dst_ae_name, dst_ae_inst, &q);

	if(p <= 0) {
		printf("Failed to open a flow to %s-%s, error %d\n",
			dst_ae_name, dst_ae_inst, p);
		return;
	}

	buf[0] = FILE_TEST_START;
	memcpy(buf + 1, path, strnlen(path, 1023));

	printf("Going to create %s\n", buf + 1);

	/* Signal the start of the transfer. */
	c = rina_write_sdu(p, buf, 1023);

	if(c <= 0) {
		printf("I/O error %d on start!\n", c);
		goto ftend;
	}

	buf[0] = FILE_TEST;

	clock_gettime(CLOCK_REALTIME, &s);
	while((res = fread(buf + 1, 1, sizeof(char) * 1023, ftr)) > 0) {
		c = rina_write_sdu(p, buf, res + 1);

		if(c != res + 1) {
			printf("We have not write enough, "
				"to write=%d, written=%d\n",
				res, c);
		} else if(c < 0) {
			printf("I/O error %d on transfer!\n", c);
			goto ftend;
		}
	}
	clock_gettime(CLOCK_REALTIME, &e);

	buf[0] = FILE_TEST_END;
	memset(buf + 1, 0, 7);

	/* Signal the start of the transfer. */
	c = rina_write_sdu(p, buf, 8);

	printf("Transfer completed in %llu second and %llu msec...\n",
		ts_to_s(e, s), ts_to_ms(e, s));

ftend:
	fclose(ftr);

	/* Release the flow on test end. */
	rina_release_flow(p);
}

void flood_test(int seconds, int avgBw) {
	/* Execute a special case of intermittent test. */
	the_test(seconds, 0, -1, avgBw, BUF_SIZE, FLOOD_TEST);
}

void handle_ctrlc(int signal) {
	printf("! CTRL-C detected; breaking the execution...\n");
	ctrlc = 1;

	if(is_server) {
		rina_stop();
	}

	ctrl_i++;

	if(ctrl_i == CTRLC_TRIPLE_FAULT) {
		printf("Forced stop of rping task!\n");

		rina_stop();
		exit(-1);
	}
}

void intermittent_test(
	int seconds, int pause, int activity, int avgBw) {

	the_test(seconds, pause, activity, avgBw, BUF_SIZE, INT_TEST);
}

void pdu_test(int seconds, int avgBw, int size) {
	/* Execute a special case of intermittent test. */
	the_test(seconds, 0, -1, avgBw, size, PDU_TEST);
}

/* Performs a complete ping test over 'n' seconds. */
void ping_test(int seconds) {
	int p = 0;
	int s = seconds;
	int c = 0; /* Count of bytes. */
	int res = 0;

	char buf[1024] = {0};
	int rnd = 0;

	struct timespec t = {0};
	struct timespec r = {0};

	struct timespec b = {0}; /* Before. */
	struct timespec a = {0}; /* After. */

	struct rina_qos q;

	t.tv_sec = 1;

	/* Format to default unreliable qos for now.*/
	qos_unreliable_default(q);

	p = rina_request_flow(ae_name, ae_inst, dst_ae_name, dst_ae_inst, &q);

	if(p <= 0) {
		printf("Failed to open a flow to %s-%s, error %d\n",
			dst_ae_name, dst_ae_inst, p);
		return;
	}

	/* Loop for s seconds. */
	while(!ctrlc && s != 0) {
		rnd = rand(); /* Generate a stupid token. */
		memcpy(buf + 1, &rnd, sizeof(int));

		/* Send a packet. */
		clock_gettime(CLOCK_REALTIME, &b);
		res = single_ping(p, 2000, buf, 64);
		if(res < 0) {
			printf("%d Test failed...\n", p);
			break;
		} else if (res == 0) {
			printf("%d no answers...\n", p);
		}

		/* Evaluate the token for out-of-order problems. */
		if(memcmp(buf + 1, &rnd, sizeof(int)) != 0) {
			printf("Out of order, seed=%d echo=%d\n",
				rnd, *(buf+1));
		} else {
			clock_gettime(CLOCK_REALTIME, &a);
			printf("RTT: %d us\n", ts_to_us(b, a));
		}

		nanosleep(&t, &r);
		s--;
	}

	/* Release the flow on test end. */
	rina_release_flow(p);
}

void * seq_test(int seconds, int avgBw) {
	/* Execute a special case of intermittent test. */
	the_test(seconds, 0, -1, avgBw, BUF_SIZE, SEQ_TEST);
}

void * serveAP(void * args) {
	struct rina_AP_info * ai = (struct rina_AP_info *)args;

	int sbytes = 0; /* Step bytes. */
	long long tbytes = 0; /* Total bytes. */
	unsigned int sp = 0; /* Wrong sequenced pdu recv... */

	int r = 0;
	char buf[1024];

	long long seq = 0; /* Seq. received. */
	long long set = 0; /* Temp seq. */

	long long sel = 0; /* Seq. losts.*/
	long long selt = 0;/* Seq. losts until report.*/

	struct timespec ss = {0}; /* Servant start. */
	/* struct timespec se = {0}; /* Servant end. */

	/* Simple Moving Average */
	unsigned int n = 0;
	float points[SMA_POINTS] = {0};
	int i = 0;
	float sma_now = 0.0;
	float sma_last = 0.0;

	struct timespec a = {0};
	struct timespec t = {0};

	FILE * logfd = 0; /* Log file FD */
	FILE * testfd = 0;/* Test file descriptor. */

	/* Adjust the name for being file name syntax compatible. */
	for(r = 0; r < 256; r++) {
		if(ai->name[r] == ':') {
			sp = 1;
		}

		if(sp) {
			ai->name[r] = 0;
		}
	}

	r = 0;
	sp = 0;

	logfd = fopen(ai->name, "w");

	if(logfd == 0) {
		printf("Could not create the log file!\n");
		goto out;
	}

	/* Request this flow to be async... */
	if(async_read) {
		rina_async_flow(ai->port);
	}

	clock_gettime(CLOCK_REALTIME, &ss);
	clock_gettime(CLOCK_REALTIME, &a);
	while(!ctrlc) {
		r = rina_read_sdu(ai->port, buf, 1024);

		if(r == 0) {
			goto loop;
		} else if(r == -1) {
			printf("Reading %d failed, error=%d\n", ai->port, r);
			break;
		} else if (r == -2) {
			printf("Flow %d terminated... out!\n", ai->port);
			break;
		}

		/*
		 * Reactions to test type here:
		 */

		if(buf[0] == PING_TEST) {
			/* NOTE: There's an memory leak if you use async on
			 * write operation, so on server me must wrap like this.
			 */
			rina_sync_flow(ai->port);
			/* 1st, Respond to the sender. */
			rina_write_sdu(ai->port, buf, PING_PACKET_SIZE);

			if(async_read) {
				rina_async_flow(ai->port);
			}
		}
		/* Does the test contains the 'ordered' flag? */
		else if(buf[0] == SEQ_TEST) {
			memcpy(&set, (void *)(buf + 1), sizeof(long long));

			/* Datagram recv out of order! */
			if(set < seq) {
				sp++;
			} else {
				seq = set;
			}
		}
		/*
		 * Starting a file transfer test!
		 */
		else if(buf[0] == FILE_TEST_START) {
			testfd = fopen(buf + 1, "wb");

			if(!testfd) {
				printf("I/O error while starting file test.\n");
			}

			printf("File test started on %s...\n", buf + 1);
		}
		/*
		 * Continuing with the file transfer test!
		 */
		else if (buf[0] == FILE_TEST) {
			if(testfd) {
				fwrite(buf + 1, 1, r-1, testfd);
			}
		}
		/*
		 * Finishing a file transfer test!
		 */
		else if(buf[0] == FILE_TEST_END) {
			if(testfd) {
				fclose(testfd);
				printf("File test started terminated; "
					"%lld bytes transfered.\n", tbytes);
			}
		}

		/*
		 * Update your statistics here:
		 */

		sbytes += r;
		tbytes += r;

		/*
		 * Report something to console here:
		 */

loop:
		clock_gettime(CLOCK_REALTIME, &t);

		if(ts_to_ms(a, t) >= report_time) {
			/*
			 * Start SMA!
			 */

			/* Will stop to increment n at SMA_POINTS. */
			if(n != SMA_POINTS) {
				n++;
			}

			/* Move everything back of on step. */
			for(i = 1; i < SMA_POINTS; i++) {
				points[i - 1] = points[i];
			}

			/* Update the last point. */
			points[SMA_POINTS - 1] =
				((float)sbytes * 8.0) / ((float)ts_to_us(a, t));

			/* Save the last.
			sma_last = sma_now;
			 */

			/* Compute the actual sma, starting from the last. */
			for(i = SMA_POINTS - 1;
				i >= 0 && SMA_POINTS - i < n;
				i--) {

				sma_now += points[i];
			}

			sma_now /= n;

			/*
			 * End SMA.
			 */

			printf("Sender:%s, "
				"port:%d, "
				"test:%x, "
				"recv:%d, "
				"total:%lld, "
				"seq:%lld, "
				"ooo: %u, "
				"bw:%f Mb/s, "
				"sma:%f Mb/s\n",
				ai->name,
				ai->port,
				buf[0],
				sbytes,
				tbytes,
				seq,
				sp,
				((float)sbytes * 8.0) /
					((float)ts_to_us(a, t)),
				sma_now);

			fprintf(logfd,
				"%s, %d, %x, %d, %lld,  %u, %f, %f\n",
				ai->name,
				ai->port,
				buf[0],
				sbytes,
				seq,
				sp,
				((float)sbytes * 8.0) /
					((float)ts_to_us(a, t)),
				sma_now);

			a.tv_sec  = t.tv_sec;
			a.tv_nsec = t.tv_nsec;

			selt = 0;
			sbytes = 0;
		}
	}

	printf("Resume for %s[%d], recv:%lld, seq:%lld, out-of-order: %u, bw:%f Mb/s\n",
		ai->name,
		ai->port,
		tbytes,
		seq,
		sp,
		((float)tbytes * 8.0) /
			((float)ts_to_us(ss, t)));

	fprintf(logfd,
		"Resume %s, %d, %d, %lld, %u, %f\n",
			ai->name,
			ai->port,
			tbytes,
			seq,
			sp,
			((float)tbytes * 8.0) /
				((float)ts_to_us(ss, t)));

	printf("Servant for port %d terminated\n", ai->port);

	fflush(logfd);
	fclose(logfd);

out:
	/* Remember to free this!! */
	free(ai);
}

/* Send and wait for a single ping test... */
int single_ping(int port, int expire_ms, char * buf, unsigned int size) {
	struct timespec a = {0};
	struct timespec b = {0};

	int c = 0;

	/* NOTE: There's an memory leak if you use async on
	 * write operation, so on server me must wrap like this.
	 */
	rina_sync_flow(port);
	c = rina_write_sdu(port, buf, size);

	if(c < 0) {
		printf("Write on %d failed, error=%d\n", port, c);
		return -1;
	}

	clock_gettime(CLOCK_REALTIME, &a);

	/* Wait for an echo! */
	do {
		c = rina_read_sdu(port, buf, size);
		clock_gettime(CLOCK_REALTIME, &b);
	} while(c == 0 && ts_to_ms(a, b) <= expire_ms);

	return c;
}

void the_test(
	int seconds,
	int pause,
	int activity,
	int avgBw,
	int size,
	char test) {

	FILE * logfd = 0; /* Log file FD */

	int p = 0;
	int s = seconds;
	int c = 0; /* Count of bytes. */
	int w = 1; /* Wait? */

	long long seq = 0; /* Sequencing for ordering test. */

	int sbytes = 0; /* Step bytes. */
	long long tbytes = 0; /* Total bytes. */
	char * buf = 0;

	struct rina_qos q;

	struct timespec last = {0}; /* Last. */
	struct timespec wait = {0}; /* Wait time. */
	struct timespec act = {0}; /* Activity time. */
	struct timespec tmp = {0};  /* Temporary. */

	struct timespec ts = {0}; /* Test start. */
	struct timespec te = {0}; /* Test end. */

	logfd = fopen(ae_name, "w");

	if(logfd == 0) {
		printf("Could not create the log file!\n");
		return;
	}

	buf = (char *)malloc(sizeof(char) * size);

	if(!buf) {
		printf("Out-of-memory");
		fclose(logfd);
		return;
	}

	memset(buf, 0, sizeof(char) * size);
	buf[0] = test;

	/* Format to default unreliable qos for now.*/
	qos_unreliable_avg(q, avgBw);

	printf("Starting experiment %d to %s, PDU at %d bytes...\n",
		test, dst_ae_name, size);

	p = rina_request_flow(ae_name, ae_inst, dst_ae_name, dst_ae_inst, &q);

	if(p <= 0) {
		printf("Failed to open a flow to %s-%s, error %d\n",
			dst_ae_name, dst_ae_inst, p);

		free(buf);
		fclose(logfd);
		return;
	}

	/* Test with no pause. */
	if(pause == 0) {
		w = 0;
	}

	clock_gettime(CLOCK_REALTIME, &ts);
	clock_gettime(CLOCK_REALTIME, &last);
	clock_gettime(CLOCK_REALTIME, &wait);
	clock_gettime(CLOCK_REALTIME, &act);

	/* Loop for s seconds. */
	while(!ctrlc && s != 0) {
		clock_gettime(CLOCK_REALTIME, &tmp);

		/* Do this only if we are not in wait state. */
		if(!w) {
			c = rina_write_sdu(p, buf, 1024);

			if(c < 0) {
				printf("Write on %d failed, error=%d\n", p, c);
				continue;
			}

			sbytes += c;
			tbytes += c;

			/* Apply the sequencing for the next send. */
			seq++;
			memcpy((void *)(buf + 1), &seq, sizeof(long long));
		}

		if(w == 0 && ts_to_ms(act, tmp) >= activity) {
			wait.tv_sec  = tmp.tv_sec;
			wait.tv_nsec = tmp.tv_nsec;

			/* This cause the rping to stop sending data.
			 * If we desire a zero pause (no idle time) this help
			 * us apply it.
			 */
			if(pause != 0) {
				w = 1;
			}
		}

		if(w == 1 && ts_to_ms(wait, tmp) >= pause) {
			act.tv_sec  = tmp.tv_sec;
			act.tv_nsec = tmp.tv_nsec;

			/* This cause the rping to start sending data. */
			w = 0;
		}

		/* Check for report and test end. */
		if(ts_to_ms(last, tmp) >= 1000) {
			/*
			printf("Port:%d, test:%x, sent:%d, seq:%u, bw:%f Mb/s\n",
				p,
				test,
				sbytes,
				seq,
				((float)sbytes * 8.0) /
					((float)ts_to_us(last, tmp)));
			*/
			fprintf(logfd,
				"%d, %x, %d, %u, %f\n",
				p,
				test,
				sbytes,
				seq,
				((float)sbytes * 8.0) /
					((float)ts_to_us(last, tmp)));

			s--;
			sbytes = 0;

			last.tv_sec  = tmp.tv_sec;
			last.tv_nsec = tmp.tv_nsec;
		}
	}
	clock_gettime(CLOCK_REALTIME, &te);

	printf("Releasing the flow on %d...\n", p);
	/* Release the flow on test end. */
	rina_release_flow(p);

	printf("Resume for %d: sent:%lld, seq:%u, bw:%f Mb/s\n",
		p,
		tbytes,
		seq,
		((float)tbytes * 8.0) /
			((float)ts_to_us(ts, te)));

	fprintf(logfd,
		"Resume %d, %lld, %u, %f\n",
		p,
		tbytes,
		seq,
		((float)tbytes * 8.0) /
			((float)ts_to_us(ts, te)));

	fflush(logfd);
	fclose(logfd);
	free(buf);
}

/*
 * Main...
 */

/* Arguments for client mode:
 * [1]    [2]        [3]        [4]         [5]         [6]
 * <name> <instance> <dif_name> <dest_name> <dest_inst> <test>
 *
 * Arguments for server mode:
 * [1]    [2]        [3]        [4]
 * <name> <instance> <dif_name> --listen
 */
int main(int argc, char ** argv) {
	int ttype = -1;

	rina_init();

	if(argc < 5) {
		printf("Usage:\n"
"client mode: <ap_name> <ap_inst> <dif_name> <dest_name> <dest_instance> <test>\n"
"    Test types: 0 - Ping, args: <duration(sec)>\n"
"                1 - Flood, args: <duration(sec)> <mgb>\n"
"                2 - Intermittent, args: <duration(sec)> <pause time(msec)> <activity time(msec)> <mgb>\n"
"                3 - Sequence, args: <duration(sec)> <mgb>\n"
"                4 - PDU size, args: <duration(sec)> <mgb> <pdu size>\n"
"                6 - File transfer, args: <file path>\n"
"\n"
"server mode: <ap_name> <ap_inst> <dif_name> --listen\n");
		return 0;
	}

	/* Out for clients and servers. */
	signal(SIGINT, handle_ctrlc);

	if(rina_create_AE(argv[1], argv[2], argv[3])) {
		printf("Error while registering AP!\n");
		return -1;
	}

	/* Server mode. */
	if(strcmp("--listen", argv[4]) == 0) {
		is_server = 1;

		if(argc > 5) {
			if(strcmp(argv[5], "--noblock") == 0) {
				printf("Using non-blocking reads...\n");
				async_read = 1;
			}
		}

		if(rina_listen_for_events(serveAP, 0, 0)) {
			printf("Server listening loop terminated!\n");
			goto unreg;
		}
	}
	/* Client mode. */
	else {
		if(argc < 8) {
			printf("Not enough arguments!\n");
			goto unreg;
		}

		ae_name = argv[1];
		ae_inst = argv[2];
		ae_dif = argv[3];
		dst_ae_name = argv[4];
		dst_ae_inst = argv[5];
		ttype = atoi(argv[6]);

		switch(ttype) {
		case PING_TEST: /* Ping! */
			if(argc != 8) {
				printf("Not the right arguments, argc=%d!\n",
					argc);
				goto unreg;
			}

			ping_test(atoi(argv[7]));
			break;
		case FLOOD_TEST: /* Flood */
			if(argc != 9) {
				printf("Not the right arguments, argc=%d!\n",
					argc);
				goto unreg;
			}

			flood_test(atoi(argv[7]), atoi(argv[8]));
			break;
		case INT_TEST: /* Intermittent test */
			if(argc != 11) {
				printf("Not the right arguments, argc=%d!\n",
					argc);
				goto unreg;
			}

			intermittent_test(
				atoi(argv[7]),
				atoi(argv[8]),
				atoi(argv[9]),
				atoi(argv[10]));
			break;
		case SEQ_TEST: /* Sequence check. */
			if(argc != 9) {
				printf("Not the right arguments, argc=%d!\n",
					argc);
				goto unreg;
			}

			seq_test(atoi(argv[7]), atoi(argv[8]));
			break;
		case PDU_TEST:
			if(argc != 10) {
				printf("Not the right arguments, argc=%d!\n",
					argc);
				goto unreg;
			}

			pdu_test(atoi(argv[7]), atoi(argv[8]), atoi(argv[9]));
		break;
		case FILE_TEST:
			if(argc != 8) {
				printf("Not the right arguments, argc=%d!\n",
					argc);
				goto unreg;
			}

			file_test(argv[7]);
			break;
		default:
			printf("Unknown test %d\n", ttype);
			goto unreg;
		}
	}

unreg:
	if(rina_release_AE(argv[1], argv[2], argv[3])) {
		printf("Error while registering AP!\n");
		return -1;
	}

	rina_stop();

	return 0;
}
