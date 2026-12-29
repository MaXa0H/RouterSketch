#ifndef ROUTERSKETCH_OS_H
#define ROUTERSKETCH_OS_H
#ifdef __cplusplus
extern "C" {
#endif
typedef unsigned int u32;
typedef unsigned short u16;
struct time_pair { int sec, fraction; };
struct poll_item { int fd; short events, revents; };
int os_read(int, void *, int);
int os_write(int, const void *, int);
int os_socket(int, int, int);
int os_close(int);
int os_ioctl(int, unsigned, void *);
int os_poll(struct poll_item *, unsigned, int);
int os_sleep(const struct time_pair *, struct time_pair *);
int os_clock(int, struct time_pair *);
void os_exit(int) __attribute__((noreturn));
#ifdef __cplusplus
}
#endif
#endif
