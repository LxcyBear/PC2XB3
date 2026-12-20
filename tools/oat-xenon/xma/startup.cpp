// Replaces the C runtime start-up. File and encoder failures are return codes. Anything else ends the program.
extern int main();
extern "C" {
    __declspec(dllimport) __declspec(noreturn) void ExitProcess(unsigned);
    __declspec(dllimport) unsigned char SystemFunction036(void*, unsigned);
    int _fltused = 0x9875;
    unsigned long long __security_cookie;
    void __security_check_cookie(unsigned long long value) {
        if (__security_cookie != value) ExitProcess(0xc0000409u);
    }
    void __GSHandlerCheck() { ExitProcess(0xc0000409u); }
    void startup() {
        if (!SystemFunction036(&__security_cookie, sizeof(__security_cookie))) ExitProcess(99);
        __security_cookie &= 0xffffffffffffull;
        if (!__security_cookie) ExitProcess(99);
        ExitProcess(main());
    }
}
