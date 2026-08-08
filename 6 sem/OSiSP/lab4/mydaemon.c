#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <string.h>
#include <errno.h>

#define CONFIG_FILE "mydaemon.conf"
#define LOG_FILE "mydaemon.log"

volatile sig_atomic_t reload_config = 0;
volatile sig_atomic_t terminate = 0;

// Обработчик сигналов
void signal_handler(int sig) {
    if (sig == SIGHUP) {
        reload_config = 1;
    } else if (sig == SIGTERM) {
        terminate = 1;
    } else {
        // Логируем сигнал
        int log_fd = open(LOG_FILE, O_WRONLY | O_APPEND | O_CREAT, 0644);
        if (log_fd < 0) {
            perror("Failed to open log file");
            return;
        }
        char buffer[256];
        int len = snprintf(buffer, sizeof(buffer), "Received signal: %d\n", sig);
        if (write(log_fd, buffer, len) < 0) {
            perror("Failed to write to log file");
        }
        close(log_fd);
    }
}

// Чтение конфигурационного файла
void read_config() {
    FILE *config = fopen(CONFIG_FILE, "r");
    if (config) {
        // Здесь можно считать список сигналов для протоколирования
        fclose(config);
    } else {
        perror("Failed to open config file");
    }
}

// Преобразование процесса в демона
void daemonize() {
    pid_t pid = fork();
    if (pid < 0) {
        perror("fork");
        exit(EXIT_FAILURE);
    }
    if (pid > 0) {
        exit(EXIT_SUCCESS);  // Завершаем родительский процесс
    }

    if (setsid() < 0) {
        perror("setsid");
        exit(EXIT_FAILURE);
    }

    // // Закрываем стандартные файловые дескрипторы
    // if (close(STDIN_FILENO) < 0) {
    //     perror("Failed to close stdin");
    //     exit(EXIT_FAILURE);
    // }
    // if (close(STDOUT_FILENO) < 0) {
    //     perror("Failed to close stdout");
    //     exit(EXIT_FAILURE);
    // }
    // if (close(STDERR_FILENO) < 0) {
    //     perror("Failed to close stderr");
    //     exit(EXIT_FAILURE);
    // }

    // // Перенаправляем стандартные файловые дескрипторы в /dev/null
    // if (open("/dev/null", O_RDONLY) < 0) {
    //     perror("Failed to redirect stdin to /dev/null");
    //     exit(EXIT_FAILURE);
    // }
    // if (open("/dev/null", O_WRONLY) < 0) {
    //     perror("Failed to redirect stdout to /dev/null");
    //     exit(EXIT_FAILURE);
    // }
    // if (open("/dev/null", O_WRONLY) < 0) {
    //     perror("Failed to redirect stderr to /dev/null");
    //     exit(EXIT_FAILURE);
    // }
}

int main(int argc, char *argv[]) {
    // Обработка команды завершения
    if (argc == 2 && (strcmp(argv[1], "-q") == 0 || strcmp(argv[1], "--quit") == 0)) {
        pid_t pid = getpid();
        kill(pid, SIGTERM);
        return 0;
    }

    // Преобразование в демона
    daemonize();

    // Устанавливаем обработчики сигналов
    struct sigaction sa;
    sa.sa_handler = signal_handler;
    sa.sa_flags = 0;
    sigemptyset(&sa.sa_mask);

    sigaction(SIGHUP, &sa, NULL);
    sigaction(SIGTERM, &sa, NULL);

    // Читаем конфигурационный файл при старте
    read_config();

    // Основной цикл демона
    while (!terminate) {
								printf("q");
        if (reload_config) {
            read_config();
            reload_config = 0;
        }
        pause();  // Ожидаем сигналы
    }

    // Завершаем демона
    int log_fd = open(LOG_FILE, O_WRONLY | O_APPEND | O_CREAT, 0644);
    if (log_fd >= 0) {
        write(log_fd, "Daemon terminated\n", 18);
        close(log_fd);
    }

    return 0;
}