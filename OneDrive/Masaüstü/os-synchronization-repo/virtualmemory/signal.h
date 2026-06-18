#include <signal.h>

/* Gelişmiş sinyal yakalayıcı fonksiyonun doğru prototipi */
typedef void (*sigaction_handler_t)(int, siginfo_t *, void *);

struct sigaction {
    union {
        void (*sa_handler)(int);               /* Klasik sinyal yakalayıcı */
        sigaction_handler_t sa_sigaction;     /* Gelişmiş sinyal yakalayıcı (SA_SIGINFO modu) */
    } __sigaction_handler;
    
    sigset_t sa_mask;    /* Sinyal işlenirken bloke edilecek diğer sinyallerin maskesi */
    int sa_flags;        /* Sinyal davranış bayrakları (Örn: SA_SIGINFO, SA_RESTART) */
    void (*sa_restorer)(void); /* Çekirdek içi kullanım içindir, kullanıcı değiştirmez */
};

#define sa_handler   __sigaction_handler.sa_handler
#define sa_sigaction __sigaction_handler.sa_sigaction

/**
 * @brief Belirli bir sinyale (Örn: SIGSEGV) yeni bir handler bağlar.
 * @param sig Yakalanacak sinyal makrosu
 * @param act Uygulanacak yeni sigaction yapısı
 * @param oact Değiştirilmeden önceki eski sigaction yapısı (İhtiyaç yoksa NULL verilir)
 */
int sigaction(int sig, const struct sigaction *restrict act, struct sigaction *restrict oact);