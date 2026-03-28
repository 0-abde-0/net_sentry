#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pcap.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>
#include <netinet/if_ether.h>

int main() {
    #if defined(_WIN32) || defined(_WIN64)
        printf("Operating System: Windows\n");

    #elif defined(__APPLE__) && defined(__MACH__)
        printf("Operating System: macOS\n");

    #elif defined(__linux__)
        printf("Operating System: Linux\n");

    #elif defined(__unix__)
        printf("Operating System: Unix\n");

    #else
        printf("Operating System: Unknown\n");
    #endif



    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_if_t *alldevs, *d;
    int i = 0, choice;

    if (pcap_findalldevs(&alldevs, errbuf) == -1) {
        printf("Error: %s\n", errbuf);
        return 1;
    }

    printf("Available interfaces:\n");

    for (d = alldevs; d != NULL; d = d->next) {
        printf("%d. %s", ++i, d->name);

        if (d->description)
            printf(" (%s)", d->description);

        printf("\n");
    }

    if (i == 0) {
        printf("No interfaces found\n");
        return 1;
    }

    printf("\nSelect interface (1-%d): ", i);
    scanf("%d", &choice);

    if (choice < 1 || choice > i) {
        printf("Invalid choice\n");
        pcap_freealldevs(alldevs);
        return 1;
    }

    for (d = alldevs, i = 1; i < choice; d = d->next, i++);
    printf("You selected: %s\n", d->name);
    pcap_t *handle = pcap_open_live(d->name, BUFSIZ, 1, 1000, errbuf);
    if (handle == NULL) {
        printf("Error opening device: %s\n", errbuf);
        pcap_freealldevs(alldevs);
        return 1;
    }
    printf("Listening on %s...\n", d->name);

const u_char *packet;
struct pcap_pkthdr header;

while (1) {
    packet = pcap_next(handle, &header);
    if (packet == NULL)
        continue;
    struct ethhdr *eth = (struct ethhdr *)packet;
    struct iphdr *ip = (struct iphdr *)(packet + sizeof(struct ethhdr));

    if (ip->protocol == IPPROTO_TCP) {

        struct tcphdr *tcp = (struct tcphdr *)(packet + sizeof(struct ethhdr) + ip->ihl * 4);
	if (ntohs(eth->h_proto) != ETH_P_IP)
    continue;

struct iphdr *ip = (struct iphdr *)(packet + sizeof(struct ethhdr));

if (ip->protocol == IPPROTO_TCP) {

    struct tcphdr *tcp = (struct tcphdr *)(packet + sizeof(struct ethhdr) + ip->ihl * 4);

    if (tcp->syn == 1 && tcp->ack == 0) {

        char src_ip[16];
        char dst_ip[16];

        strcpy(src_ip, inet_ntoa(*(struct in_addr *)&ip->saddr));
        strcpy(dst_ip, inet_ntoa(*(struct in_addr *)&ip->daddr));

        if (strcmp(src_ip, "192.168.1.6") != 0) {

            printf("New connection detected:\n");
            printf("[IPv%d] %s:%d → %s:%d\n",
                   ip->version,
                   src_ip,
                   ntohs(tcp->source),
                   dst_ip,
                   ntohs(tcp->dest));
        }
    }
}
    }
}
}
