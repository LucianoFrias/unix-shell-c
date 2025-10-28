#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>

#define MAX_INPUT 1024

int main() {
    char input[MAX_INPUT];

    while (1) {
        printf("> ");
        fflush(stdout);

        if (!fgets(input, MAX_INPUT, stdin))
            break;

        // Quitar salto de línea
        input[strcspn(input, "\n")] = 0;

        if (strcmp(input, "exit") == 0)
            break;

        // Estructuras necesarias para crear el proceso
        STARTUPINFO si;
        PROCESS_INFORMATION pi;

        ZeroMemory(&si, sizeof(si));
        si.cb = sizeof(si);
        ZeroMemory(&pi, sizeof(pi));

        // CreateProcess necesita un buffer modificable
        char command[MAX_INPUT];
        strcpy(command, input);

        // Crear proceso hijo
        if (!CreateProcess(
                NULL,           // nombre del ejecutable (NULL -> se usa el de la línea)
                command,        // línea de comando completa
                NULL,           // atributos de seguridad del proceso
                NULL,           // atributos de seguridad del hilo
                FALSE,          // heredar handles
                0,              // flags de creación
                NULL,           // entorno
                NULL,           // directorio actual
                &si,            // información de startup
                &pi)) {         // información del proceso
            printf("Error al ejecutar comando (código %lu)\n", GetLastError());
            continue;
        }

        // Esperar a que termine
        WaitForSingleObject(pi.hProcess, INFINITE);

        // Cerrar handles
        CloseHandle(pi.hProcess);
        CloseHandle(pi.hThread);
    }

    return 0;
}
