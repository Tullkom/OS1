#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/utsname.h>
#include <sys/sysinfo.h>

int main() {
    struct utsname uname_info;
    struct sysinfo sys_info;
    FILE *fp;
    char line[256];
    int process_count = 0;

    // Получаем версию ядра
    if (uname(&uname_info) == 0) {
        printf("Версия ядра: %s\n", uname_info.release);
    } else {
        perror("Ошибка при получении информации о ядре");
        return 1;
    }

    // Получаем время работы системы (аптайм)
    if (sysinfo(&sys_info) == 0) {
        long uptime_seconds = sys_info.uptime;
        long days = uptime_seconds / 86400;
        long hours = (uptime_seconds % 86400) / 3600;
        long minutes = (uptime_seconds % 3600) / 60;
        long seconds = uptime_seconds % 60;
        
        printf("Время работы системы: %ld дней, %02ld:%02ld:%02ld\n", 
               days, hours, minutes, seconds);
    } else {
        perror("Ошибка при получении информации о системе");
        return 1;
    }

    // Подсчитываем количество процессов через /proc
    fp = popen("ls -1 /proc | grep -E '^[0-9]+$' | wc -l", "r");
    if (fp != NULL) {
        if (fgets(line, sizeof(line), fp) != NULL) {
            process_count = atoi(line);
            printf("Количество запущенных процессов: %d\n", process_count);
        }
        pclose(fp);
    }

    // Выводим список смонтированных файловых систем
    printf("\nСмонтированные файловые системы:\n");
    fp = fopen("/proc/mounts", "r");
    if (fp != NULL) {
        while (fgets(line, sizeof(line), fp) != NULL) {
            printf("%s", line);
        }
        fclose(fp);
    } else {
        perror("Не удалось открыть /proc/mounts");
        return 1;
    }

    return 0;
}