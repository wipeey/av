# Linux-based antivirus prototype for personal education purposes

## What I'd like to implement 
- 1st stage: signature check against known malware signatures
- 2nd stage: heuristic (code resembling a known family, obfuscated/packed code, odd structure, suspicious traits...)
- 3rd stage: sandboxing/emulation
- 4th stage: behavioural (monitor the process in real time on the real system, blocking suspicious actions)

## Current stage
### 1st stage: Signature-based check

For now, the only way to analyze files is through ./av <file> for single checks and ./av -r <directory> for recursive directory file checking. Later on, it'd be interesting to make it a systemd service to analyze executed files live.

As the file hash calculation process can take a while depending on the file size, the program will first check if the said file's size corresponds to some of the flagged files in DB. If it does, then the file's signature is calculated and compared against the potential malicious signatures.

*NB: For now, the DB is a .dat file of following format: file size in bytes, signature. e.g: 208238746,fbacc6cbc325880bb02f508c27cbe02ab78ed09c510364c0f469a7ca3e4a4ddf*


## Build
Requires: gcc, make and OpenSSL

```
make
./av <file>
```
