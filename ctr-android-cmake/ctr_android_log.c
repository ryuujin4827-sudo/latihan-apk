#include <SDL3/SDL.h>
#include <stdio.h>
#include <string.h>
#include <signal.h>
#include <unistd.h>
#include <dlfcn.h>
#include <ucontext.h>

static FILE *g_ctrLog = NULL;

static void ctr_sdl_log(void *ud, int cat, SDL_LogPriority pri, const char *msg)
{
    (void)ud;
    if (g_ctrLog) { fprintf(g_ctrLog, "[SDL %d/%d] %s\n", cat, (int)pri, msg); fflush(g_ctrLog); }
}

static void ctr_crash(int sig, siginfo_t *si, void *uc_)
{
    char buf[300];
    Dl_info info;
    unsigned long pc = 0;
    memset(&info, 0, sizeof(info));
#if defined(__arm__)
    pc = ((ucontext_t *)uc_)->uc_mcontext.arm_pc;
#endif
    dladdr((void *)pc, &info);
    int n = snprintf(buf, sizeof(buf),
        "\n*** CRASH sinyal=%d alamat=%p pc=%p lib=%s offset=0x%lx\n",
        sig, si->si_addr, (void *)pc, info.dli_fname ? info.dli_fname : "?",
        info.dli_fbase ? pc - (unsigned long)info.dli_fbase : 0UL);
    if (g_ctrLog) { int fd = fileno(g_ctrLog); write(fd, buf, n); fsync(fd); }
    signal(sig, SIG_DFL);
    raise(sig);
}

__attribute__((constructor)) static void ctr_log_init(void)
{
    struct sigaction sa;
    int sigs[5] = { SIGSEGV, SIGABRT, SIGBUS, SIGFPE, SIGILL };
    int i;
    g_ctrLog = fopen("/sdcard/Download/ctr_log.txt", "w");
    if (!g_ctrLog) return;
    setvbuf(g_ctrLog, NULL, _IONBF, 0);
    fprintf(g_ctrLog, "log dimulai\n");
    dup2(fileno(g_ctrLog), 1);
    dup2(fileno(g_ctrLog), 2);
    SDL_SetLogOutputFunction(ctr_sdl_log, NULL);
    memset(&sa, 0, sizeof(sa));
    sa.sa_sigaction = ctr_crash;
    sa.sa_flags = SA_SIGINFO;
    for (i = 0; i < 5; i++) sigaction(sigs[i], &sa, NULL);
}
