#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <string.h>
#include <errno.h>

#define CONFIG_FILE "/etc/mydaemon.conf"
#define LOG_FILE "/var/log/mydaemon.log"
#define PID_FILE "/var/run/mydaemon.pid"

volatile sig_atomic_t reload_config = 0;

void signal_handler(int signo) {
    FILE *log = fopen(LOG_FILE, "a");
    if (log) {
        fprintf(log, "Received signal: %d\n", signo);
        fclose(log);
    }
    if (signo == SIGHUP) {
        reload_config = 1;
    } else if (signo == SIGTERM) {
        remove(PID_FILE);
        exit(0);
    }
}

void daemonize() {
    pid_t pid = fork();
    if (pid < 0) exit(EXIT_FAILURE);
    if (pid > 0) exit(EXIT_SUCCESS);
    
    umask(0);
    
    if (setsid() < 0) exit(EXIT_FAILURE);
    
    signal(SIGHUP, SIG_IGN);
    
    pid = fork();
    if (pid < 0) exit(EXIT_FAILURE);
    if (pid > 0) exit(EXIT_SUCCESS);
    
    chdir("/");
    
    close(STDIN_FILENO);
    close(STDOUT_FILENO);
    close(STDERR_FILENO);
}

void write_pid() {
    FILE *pid_file = fopen(PID_FILE, "w");
    if (pid_file) {
        fprintf(pid_file, "%d\n", getpid());
        fclose(pid_file);
    }
}

void load_config(int *signals, int *count) {
    FILE *file = fopen(CONFIG_FILE, "r");
    if (!file) return;
    *count = 0;
    while (fscanf(file, "%d", &signals[*count]) == 1 && *count < 32) {
        (*count)++;
    }
    fclose(file);
}

int main(int argc, char *argv[]) {
    if (argc > 1 && strcmp(argv[1], "-q") == 0) {
        FILE *pid_file = fopen(PID_FILE, "r");
        if (pid_file) {
            int pid;
            fscanf(pid_file, "%d", &pid);
            fclose(pid_file);
            kill(pid, SIGTERM);
        }
        exit(0);
    }
    
    daemonize();
    write_pid();
    
    int signals[32], count = 0;
    load_config(signals, &count);
    
    struct sigaction sa;
    sa.sa_handler = signal_handler;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;
    
    for (int i = 0; i < count; i++) {
        sigaction(signals[i], &sa, NULL);
    }
    
    sigaction(SIGHUP, &sa, NULL);
    sigaction(SIGTERM, &sa, NULL);
    
    while (1) {
        pause();
        if (reload_config) {
            load_config(signals, &count);
            reload_config = 0;
        }
    }
    return 0;
}

/*
Гайд по запуску и проверке работы:

1. Компиляция:
   gcc -o mydaemon mydaemon.c

2. Создание конфигурационного файла:
   echo "2 15" > /etc/mydaemon.conf   # SIGINT (2) и SIGTERM (15)

3. Запуск демона:
   sudo ./mydaemon

4. Проверка работы:
   cat /var/run/mydaemon.pid   # Узнать PID демона
   sudo kill -SIGHUP $(cat /var/run/mydaemon.pid)  # Перечитать конфиг
   sudo kill -SIGTERM $(cat /var/run/mydaemon.pid) # Завершить демон

5. Проверка логов:
   cat /var/log/mydaemon.log

6. Альтернативное завершение через команду:
   sudo ./mydaemon -q
*/
