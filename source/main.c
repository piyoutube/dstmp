#include <nds.h>
#include <dswifi9.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

static void fetch(const char *host, const char *path) {
    iprintf("\n-- DNS %s ...\n", host);
    struct hostent *h = gethostbyname(host);
    if (!h) { iprintf("DNS FAILED\n"); return; }
    unsigned char *a = (unsigned char*)h->h_addr_list[0];
    iprintf("IP %d.%d.%d.%d\n", a[0], a[1], a[2], a[3]);

    int s = socket(AF_INET, SOCK_STREAM, 0);
    if (s < 0) { iprintf("socket FAILED\n"); return; }
    struct sockaddr_in sain;
    memset(&sain, 0, sizeof(sain));
    sain.sin_family = AF_INET;
    sain.sin_port = htons(80);
    sain.sin_addr.s_addr = *(unsigned long*)(h->h_addr_list[0]);
    if (connect(s, (struct sockaddr*)&sain, sizeof(sain)) < 0) {
        iprintf("connect FAILED\n"); closesocket(s); return;
    }
    char req[512];
    snprintf(req, sizeof(req),
        "GET %s HTTP/1.0\r\nHost: %s\r\nUser-Agent: Nintendo DS dstmp\r\nConnection: close\r\n\r\n",
        path, host);
    send(s, req, strlen(req), 0);
    iprintf("sent, receiving:\n");
    char buf[256];
    int total = 0, shown = 0;
    int n;
    while ((n = recv(s, buf, sizeof(buf)-1, 0)) > 0) {
        total += n;
        if (shown < 1200) {
            buf[n] = 0;
            // print only printable-ish
            for (int i = 0; i < n && shown < 1200; i++, shown++) {
                char c = buf[i];
                if (c == '\r') continue;
                if (c >= 32 && c < 127) putchar(c);
                else if (c == '\n') putchar('\n');
                else putchar('.');
            }
        }
    }
    iprintf("\n-- total %d bytes\n", total);
    shutdown(s, 0);
    closesocket(s);
}

int main(void) {
    consoleDemoInit();
    iprintf("dstmp - DS internet test\n");
    iprintf("Connecting via WFC data ...\n");
    iprintf("(set up Wi-Fi in a WFC game first)\n\n");
    if (!Wifi_InitDefault(WFC_CONNECT)) {
        iprintf("Failed to connect!\n");
    } else {
        unsigned long ip = Wifi_GetIP();
        unsigned char *a = (unsigned char*)&ip;
        iprintf("Connected! My IP %d.%d.%d.%d\n", a[0], a[1], a[2], a[3]);
        fetch("api.ipify.org", "/");
        iprintf("\nA: plain text  B: /dat page\nY: example.com  START: exit\n");
    }
    while (pmMainLoop()) {
        swiWaitForVBlank();
        scanKeys();
        int keys = keysDown();
        if (keys & KEY_START) break;
        if (keys & KEY_A) {
            consoleClear();
            fetch("api.ipify.org", "/");
            iprintf("\nA: plain text  B: /dat page\nY: example.com  START: exit\n");
        }
        if (keys & KEY_Y) {
            consoleClear();
            fetch("example.com", "/");
            iprintf("\nA: plain text  B: /dat page\nY: example.com  START: exit\n");
        }
    }
    return 0;
}
