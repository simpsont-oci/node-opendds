/* mcast recv|send <ifaddr>: one process joins/receives, another sends, on 239.255.0.1:17400 */
#include <arpa/inet.h>
#include <errno.h>
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <unistd.h>
int main(int c, char** v) {
  if (c < 3) return 2;
  int s = socket(AF_INET, SOCK_DGRAM, 0), one = 1, i, ok = 0;
  struct in_addr ifa; inet_aton(v[2], &ifa);
  struct sockaddr_in a; memset(&a, 0, sizeof a);
  a.sin_family = AF_INET; a.sin_port = htons(17400);
  if (!strcmp(v[1], "recv")) {
    setsockopt(s, SOL_SOCKET, SO_REUSEPORT, &one, sizeof one);
    if (bind(s, (struct sockaddr*)&a, sizeof a)) { perror("bind"); return 1; }
    struct ip_mreq m; inet_aton("239.255.0.1", &m.imr_multiaddr); m.imr_interface = ifa;
    if (setsockopt(s, IPPROTO_IP, IP_ADD_MEMBERSHIP, &m, sizeof m)) { perror("join"); return 1; }
    struct timeval t = {6, 0}; setsockopt(s, SOL_SOCKET, SO_RCVTIMEO, &t, sizeof t);
    char b[64]; struct sockaddr_in f; socklen_t l = sizeof f;
    ssize_t n = recvfrom(s, b, sizeof b, 0, (struct sockaddr*)&f, &l);
    if (n < 0) { printf("  recv: NOTHING (%s)\n", strerror(errno)); return 1; }
    printf("  recv: OK %zd bytes from %s\n", n, inet_ntoa(f.sin_addr)); return 0;
  }
  setsockopt(s, IPPROTO_IP, IP_MULTICAST_IF, &ifa, sizeof ifa);
  inet_aton("239.255.0.1", &a.sin_addr);
  for (i = 0; i < 5; ++i) {
    if (sendto(s, "hello", 5, 0, (struct sockaddr*)&a, sizeof a) == 5) ++ok;
    else printf("  send: %s\n", strerror(errno));
    usleep(300000);
  }
  printf("  send: %d/5 ok\n", ok); return ok != 5;
}
