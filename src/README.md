# Source layout

Sources are grouped by subsystem; character-specific implementations are under
`characters/<name>/`. `config/modules.toml` describes the intended taxonomy. It
does not establish the original translation units or binary ownership.

Every confirmed authored 1.06a function has source here. `config/implemented.csv`
records the selected source and `config/matches.csv` the accepted exact
functions; a file's presence or a successful compile establishes neither.

Obtain current counts with
`scripts/repo-python scripts/report-reconstruction-status.py --summary`.
Start from the [current handoff](../docs/RE_HANDOFF.md), then consult
the [Aya](../docs/AYA_EVIDENCE.md) or [Reimu](../docs/REIMU_EVIDENCE.md)
note before changing those large roots.
