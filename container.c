#define _GNU_SOURCE

#include <sched.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>


#define UKURAN_STACK (1024 * 1024)

static int jalanin_container(void* argumen) {
  (void)argumen;

  printf("[container] PID prosesnya: %d\n", getpid());

  const char* nama_host_container = "container-belajar";

  if (sethostname(nama_host_container, strlen(nama_host_container)) == -1) {
    perror("[container] gagal wak mengubah si hostname");

    return EXIT_FAILURE;
  }

  printf("[conatiner] hostnamenya sudah jadi dengan nama: %s\n", nama_host_container);

  char* argumen_shell[] = {
    "/bin/sh",
    NULL,
  };

  execv("/bin/sh", argumen_shell);

  perror("[container] gagal untuk jalanin si shellnya");

  return EXIT_FAILURE;
}

int main(void) {
  printf("[HOST] PID DARI PARENT: %d\n", getpid());

  char *stack = malloc(UKURAN_STACK);

  if (stack == NULL) {
    perror("[HOST] gagal untuk kita alokasikan stack");

    return EXIT_FAILURE;
  }

  char* puncak_stack = stack + UKURAN_STACK;


  int flags = CLONE_NEWUTS | CLONE_NEWPID | SIGCHLD;

  pid_t pid_container = clone(jalanin_container, puncak_stack, flags, NULL);

  if (pid_container == -1) {
    perror("[HOST] gagal untuk ngebuat dari si kontainer");

    free(stack);

    return EXIT_FAILURE;
  }

  printf("[HOST] container dibuat dengan PID: %d\n", pid_container);

  if (waitpid(pid_container, NULL, 0) == -1) {
    perror("[HOST] gagal menunggu dari si containernya");
    free(stack);

    return EXIT_FAILURE;
  }

  free(stack);

  printf("[HOST] container telah berhenti\n");

  return EXIT_SUCCESS;
}
