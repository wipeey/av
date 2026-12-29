# Linux-based antivirus prototype for personal education purposes

## What's to be implemented (hopefully)
- 1st stage: signature check against known malware signatures
- 2nd stage: heuristic (code resembling a known family, obfuscated/packed code, odd structure, suspicious traits...)
- 3rd stage: sandboxing/emulation
- 4th stage: behavioural (monitor the process in real time on the real system, blocking suspicious actions)

## Build
Requires: gcc, make and OpenSSL

```
make
./av <file>
```
