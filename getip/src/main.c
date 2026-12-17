//
// Created by Abdullah Rafsan on 17/12/26.
//

#include <stdio.h>
#include <sys/socket.h>
#include <stdbool.h>
#include <ifaddrs.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>

int main() {
    struct ifaddrs* ifaddr_val = malloc(sizeof(struct ifaddrs));
    const char* saved_if = "";

    if (getifaddrs(&ifaddr_val) != 0) {
        fprintf(stderr, "Failed to get interfaces :(\n");
        return -1;
    }
    const struct ifaddrs* tmp = ifaddr_val;
    char* current_ip = malloc(INET6_ADDRSTRLEN);
    while (true) {
        if (tmp == NULL) break;
        struct sockaddr* sa = tmp->ifa_addr;
        switch (sa->sa_family) {
        case AF_INET:
            {
                const struct sockaddr_in* ssin = (struct sockaddr_in*) sa;
                inet_ntop(AF_INET, &ssin->sin_addr, current_ip, INET6_ADDRSTRLEN);
                if (strcmp(tmp->ifa_name, saved_if) != 0) printf("Interface: \033[34;1m%s\033[0m\n", tmp->ifa_name);
                saved_if = tmp->ifa_name;
                printf("  \033[32;1m%s\033[0m\n", current_ip);
                break;
            }
        case AF_INET6:
            if (getenv("IP6") != NULL) {
                const struct sockaddr_in6* ssin = (struct sockaddr_in6*) sa;
                inet_ntop(AF_INET6, &ssin->sin6_addr, current_ip, INET6_ADDRSTRLEN);
                if (strcmp(tmp->ifa_name, saved_if) != 0) printf("Interface: \033[34;1m%s\033[0m\n", tmp->ifa_name);
                saved_if = tmp->ifa_name;
                printf("  \033[31;1m%s\033[0m\n", current_ip);
            }
            break;
        default:
            break;
        }
        tmp = tmp->ifa_next;
    }
    free(current_ip);

    freeifaddrs(ifaddr_val);

    return 0;
}
