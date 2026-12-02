# Network rejection: full EH prevents a false exact promotion

The real four-TU receive and seven-TU initialization CIL graphs both reproduce
all 122 main-body bytes of 415B90 after the two known handler/cookie address
replays. This is still NOT a complete exact acceptance. The former main-only
diagnostic did not check the cleanup ABI.

## Newly closed metadata question

The full source handler 27 strictly replays to 6BD688 through its actual named
security-cookie check, C++ frame handler and FuncInfo reference. Complete
FuncInfo36 at 6E3C5C and one-state unwind map 8 at 6E3C54 agree after their typed
pointer fields are replayed; all source HIGHLOW fields are accounted for.
Their SHA256 values are:
- FuncInfo:1b16dd044ca1c20e94f302ecc12d859fb62fa2dcaa1b408c287da5eb179b568b
- unwind:8ee39b90c026f2cff8df2a14ae48cc4f2254eb4920d07e070d1276993c8be6c3

But native cleanup 6BD680/8 derives ECX from EBP-10 and tail-jumps to 401870.
Source cleanup derives EAX instead. Even after diagnostic tail-target replay,
one nonrelocation byte at action+1 differs. The real source guard destructor
is 13 bytes and consumes EAX; native 401870/13 consumes ECX. Their instruction
register fields differ at+1/+3/+5. Both call the real LeaveCriticalSection IAT,
but that semantic similarity does not make their ABI or bytes identical.
No caller or EH credit is awarded from the matching main body and metadata.

## One genuine shared-type control

Peer removal, acceptance and receive currently use three independent nominal
lock-guard views with the same pointer field and Enter/Leave behavior. Native
unwind paths call the same 401870 entry. A private all-CIL control replaces
these three views with one shared RAII definition, preserving all actual
callers, operations and storage. It introduces no extra export, COFF barrier,
noinline, fake register declaration or padding.

That source-backed type-sharing hypothesis does not close the difference:
root 122 still matches only as a main-body diagnostic; the shared destructor
still uses EAX, and the same action+1 / destructor+1,+3,+5 differences remain.
The hypothesis is not retained in gameplay source or promoted as original
nominal-type recovery. A guessed COFF destructor barrier or forced ECX would
not be evidence and was not introduced.

The caller's switch-bearing receive graph also remains outside the ordinary
private-caller closed-CFG contract. Fixing only its selection would therefore
not solve the independently demonstrated full-EH mismatch.

Source, match units, origins and all progress totals stay unchanged. This path is
closed under these current source graphs until independent source/build-boundary
evidence changes the cleanup ABI.

## Independently exact guard destructor and missing inventory entry, 2026-12-02

The selected ordinary receive TU already emits `NetworkReceiveLock::~NetworkReceiveLock`
as a complete 13-byte COFF COMDAT. It strictly equals raw target `0x401870`:
`412c589f58569051c096c915309abad468ab352f9d5d1272d8f932312177f428`.
The five instructions load the stored wrapper pointer, add four, call the
PE-attested `LeaveCriticalSection` IAT and return. Seven INT3 bytes separate
this entry from the accepted 25-byte constructor; three more follow its RET
before 401880.
The full IAT DIR32 at +8 is replayed by the comparator.

This entry was absent from the candidate inventory. It is now registered and
selected with the existing constructor's explicit source class. Unlocking is
an authored destructor body: destroying its pointer member implicitly would
perform no such operation. No new destructor definition or forced emission is
needed. The network unit freshly retains entry14 and constructor25 and adds
this complete 13-byte match. Key148 and checked-access33 remain uncredited
origin-review controls. The larger receive/request functions stay nonexact.

The omission also blocked the existing BGM lifetime unit's target-callee map.
With the entry present, that full comparison reaches its actual unresolved
cleanup ABI: lookup404330 still fails cleanup funclet0, and its linked lock
destructor consumes EAX. The four previously accepted BGM lifetime functions
(402880,403F60,4180F0,418A00), including required EH, replay exact individually.
Thus the ordinary ECX provider is now independently qualified, while the
current CIL cleanup mismatch remains. Original guard TU/link ownership is open.

Current formal receipts are `receive-lock.json`, `bgm-lifetime-with-guard.json`
and `bgm-accepted.json` in `build/network-context-work/`. No gameplay source or
compiler flags change in this checkpoint.
