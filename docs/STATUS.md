# Status & handoff

**Read this first when you pick the project up.** It records what is in
flight, what is verified, what is blocked, and what to do next. Whoever ends a
work session updates it (keep it short — history belongs in git and
`ROADMAP.md`).

_Last updated: 2026-12-05 14:35 UTC by the orchestrator session `session_01EzvFJjKtQS4jA7RFjNzhXR`. This file and the PR bodies are the whole state; cloud sessions do not carry over between accounts._

## How work runs

As a software factory — see [`FACTORY.md`](FACTORY.md) (hourly Scanner and
Visual QA sessions open issues; one Reviewer session per PR; the live
orchestrator session fans issues and ROADMAP items out to worktree agents,
one `feat/<id>` branch + PR each) on top of the cycle mechanics in
[`CYCLE.md`](CYCLE.md) and the lessons in [`LEARNINGS.md`](LEARNINGS.md).
Feature PRs never edit `LEARNINGS.md` or this file; their lessons go in the
PR body under "Lessons for LEARNINGS" and the orchestrator carries them over.

## Current focus

The owner's release plan, re-ordered on 2026-11-29. Do not re-litigate it without the owner:

| Release | Theme | Contents |
|---|---|---|
| **v0.3.0** | vistas and weather | clouds v2 + AP + froxel fog, vista terrain, aerial perspective at range, weather, packaging fixes, world-clock SDK views |
| v0.4.0 | lighting and world | **Scope locked by the owner 2026-12-04 ~16:00:** the in-flight work (#455 R14.2, #553 PBR Neutral, #569 transparent CSM, #588/#597 GI thin surfaces and roof leak, #594 L4 GPU tests, #600/#601 capture determinism, #587 RTS map, #592/#602 decals) plus R15.2.1 (rest: ocean, precipitation, particles, fog, #598), R15.2.5 (probe spacing, #442), R24.3 (decal receivers + emissive), #192 (terrain texture calibration), R14.4 (GPU density placement + biome recipes over MCP). R15.2.4 (real-GPU timings) joins only if the owner runs the RTX 3070 timings. Already done: R14.1/R14.2, R15.1, R16.1–R16.3, R24.1/R24.2, #212/#246, asset import over MCP (#293), look-target CI (#322). |
| v0.5.0 | editor | E1, E2, E3, E8 |
| v0.6.0 | shipping a game: **an RTS skirmish** | G21 RTS building blocks + the G21.5 sample skirmish, G6.1 in-game UI, G20 window and display modes (incl. starting a scene fullscreen), G11, P7, P8.1 |

**The engine's edge (owner, 2026-12-01): RTS building blocks (G21) plus a comprehensive MCP for debugging and editing (A14).** v0.6.0 ships an RTS skirmish as its sample game. A14 has one continuous worker (started 2026-12-02 00:35). Standing direction: **MCP and Claude Code should reach almost everything.** Anything a Lua script or the editor can do needs an MCP path too (the "MCP parity" rule below). The coverage audit is done (`docs/mcp-coverage.md`).

Decisions already made:

- macOS: ship through Vulkan-on-Metal (MoltenVK / KosmicKrisp) now; keep the RHI ready for a native Metal backend later (P2 seam, P5 backend).
- Audio: miniaudio. Scripting: Lua 5.4 + sol2 (G7).
- MCP: a Rust server (`tools/quat-mcp`, rmcp crate) bridging to the engine's loopback JSON-RPC endpoint; the engine never speaks MCP itself.
- Steam: Steamworks behind an engine interface; the owner must add the SDK manually (Valve partner download).

## Releases

- **v0.1.0** on `b6741a5`; **v0.2.0** on `8cbfa4d7` (2026-11-29). cozy-builder pins v0.2.0.
- **v0.3.0** on `8b4a1510`, published 2026-11-30 13:48 UTC with 9 archives; the `release.yml` run was green.
- Stale branches (`claude/release-v0.3.0-dryrun`, `feat/asset-import-293-wip`, `feat/mcp-parity-275-276-278-wip`) and the stray `V0.2.0` tag were deleted by the owner on 2026-12-01; the real `v0.2.0` stays. Sessions get HTTP 403 on branch deletes, so list future deletions here for the owner.
- Release steps: `docs/RELEASING.md`. Notes plus version bumps (`scripts/check-versions.py` lists every place), the dry run, then **the owner pushes the tag** (cloud sessions get HTTP 403 on tag pushes).

## Merged since v0.3.0 (2026-11-30)

- 2026-12-01 18:50: #340, the pinned, checksummed vcpkg-tool fetch (closes #308). It was the first merge after a 5-hour runner stall.
- 2026-12-02 09:18: #382, A14.2 crash and assert reports readable after the engine dies (closes #329; follow-ups #386).
- 2026-12-02 09:01: #371, one file per CI screenshot row (closes #369; ends the ci-screenshots.sh conflicts).
- 2026-12-02 08:35: #384, the basisu job-pool deadlock fix and thread-count-independent KTX2 cooks (closes **#361**, the Windows test hang).
- 2026-12-02 08:31: #372, A14.2 scene.query (closes #326; follow-ups #381).
- 2026-12-02 07:58: #366, scene and glTF asset paths confined to the project root (closes #363; TOCTOU follow-up #385). 06:5x: #364, G21 RTS design doc (owner's decisions recorded).
- 2026-12-02 06:19: **#285, R15.1 dynamic GI tier 0** (DDGI-style probe cache over a voxel scene, off by default; the original GI goal). gi-room shows wall colour bleed. Follow-ups: #344 toroidal voxel scrolling and R15.2 in ROADMAP. **Owner:** RTX 3070 timings per #285's "For the owner" section (target ≈1.5 ms for all GI passes).
- 2026-12-02 06:02: #377, cook stamps and the cooked-model cache key on the quat-cook binary hash (closes #376).
- 2026-12-02 05:50: #375, A14.3 project authoring over remote and MCP: input map, game.json, data files, build folder (#335).
- 2026-12-02 05:32: #357, CI per-job timeout-minutes (≈2× p95, cold-build headroom; closes #360) and the ocean-coast timeout + "Not rendered" reporting (closes #355).
- 2026-12-02 ~05:00: #373 animation.pose (part of #333) and #374 atomic scene.batch with rollback (#334), the first A14 merges.
- 2026-12-02 03:09: #316, clouds look pass: Eddington two-stream multiple scattering, closed overcast decks, mostly-cloudy seasons, grey night clouds, #310 speck fix (closes #157/#223/#246/#310/#341/#343). Look targets re-blessed (39 rows). Debt: sunset hue window pending the owner's #367 (ACES vs AgX); #368 IBL cloud fill; #351 cost (+40 % cloud pass).
- 2026-12-02 ~02:15: #362, per-test watchdog + test names on stderr (refs #361; the hang's root cause stays open, #370 follow-up).
- 2026-12-02 ~01:30: #352, glTF morph targets (load, animate, GPU compute pass before skinning; closes #302; overlay port for #353; follow-ups #350, #359).
- 2026-12-02 ~00:37: #342, FBX import (ufbx) and declared commercial licences in asset_import / quat-cook (closes #338). Packaging option A; KTX2 loose images are #354.
- 2026-12-02 00:36: #322, S10 look-target CI: 40 scenes checked against blessed references with FLIP and Lab bands (closes #321). Follow-up S10.4: move CAPTURE_CHECKS flags into targets. #316 re-blesses 39 rows (cloud look).
- 2026-12-02 ~00:09: #314, G15.2 follow camera with Lua hooks (closes #309; covers #305's first point via `camera.active.set`). #358, ocean.heights batch bounds + float wrap (closes #356; follow-up #365).
- 2026-12-01 23:48: #349, CI caches pinned tool downloads (verified digests) and apt `.deb`s (#348); macOS runs on PRs only for macOS-relevant paths (owner-approved), always in the queue and on master. Verify the skip on the first renderer-only PR run.
- 2026-12-01 22:08: #323, the macOS editor crash when moving between displays (closes #320). Owner: the 2-minute manual Mac check is in the PR body. Follow-up #339.
- 2026-12-01 ~20:45: #318, fog cluster binning + IBL reflected bindings (#212 parts 2–3, ticks R13.3).
- 2026-12-01 ~20:30: #315, glTF animation fixes (#301 skin hierarchy, #302 morph part, #300); #313, terrain texture sets (#187 + #295). #352 (morph targets) retargets to master.
- 2026-12-01 19:52: #292, R14.1 wet ground (puddles, wet albedo/roughness, the wet normal in its own target). Follow-up #347.
- 2026-12-01: #282 R16.1 FFT ocean (renders checked: only the 3 ocean rows are new).
- 2026-12-01:
  - #291: MCP parity for editor selection, audio state and `profile_reset` (#279, #280).
  - #294: `asset_import` (#293). Every review finding is fixed, plus a DNS filter for private addresses. **The owner smoke-tests the live sources on master.**
- #284 and #297 (STATUS handoffs), #286 (MCP parity: `scene.duplicate`, `input.inject_device`, `asset.list`), #296 (CI network retries).
- `c36c8251`: the CI screenshot merge for single-shard PR runs (#299; it closes once a PR's screenshots publish again).

## Merged on 2026-11-29 / 30

- **Rendering:**
  - #145 clouds v2 (Nubis), aerial perspective, froxel fog;
  - #150 terrain material layers;
  - #183 CDLOD far field to the horizon;
  - #181 vista terrain (R27.1);
  - #169 precipitation;
  - #214 exposure key / dusk compensation;
  - #283 v0.3.0 notes and version bumps; #274 (#271) ambient estimate from the live atmosphere;
  - #178 R27.4 aerial perspective at range + height fog;
  - #263 lightning strike requests in the registry context.
- **SDK and packaging:**
  - #216 v0.2.0;
  - #266, which ships engine runtime data and the `mcp` folder, checks versions, and fixes the Windows star-field path;
  - #269 fixes the Windows release smoke (cp1252);
  - #267 bounds glTF accessors (security; follow-ups in #268).
- **CI:**
  - #244 tiers (light PR tier, full queue tier) plus sccache;
  - #258 `ci:full` label re-run;
  - #240 action bumps;
  - #272 Linux job timeout of 180 min.
- **Other:** #245 persisted pipeline cache, #250 S9.7.2 snapshot hooks, #239 editor input and app icon.

## Handoff to a new account (owner, 2026-12-02 ~12:00 UTC)

**The factory is stopped.** At the owner's request every worker and reviewer session was told to commit and push its work, update its PR body's Handoff and stop. All scheduled tasks on the old account are disabled (the orchestrator check-in, Scanner, Visual QA and every worker reminder). Nothing below depends on old session IDs: **resume each PR from its branch and its PR body.**

Merge rule (unchanged): CI green on every OS, no open blocking review, and renders diffed against the latest master run. **New: PRs touching rhi, renderer, shaders or GPU tests carry `ci:full` and pass `--validation` locally before they are queued** (the GPU tier runs only in the merge queue otherwise; see LEARNINGS). Known render noise: editor fps text; #319's bistable pair (cinematic 0.045/51, terrain-forest 0.027/68); scatter-curves ≤ 8; vista-valley ≤ 14.

### Open PRs, in priority order

| PR | What | State at the stop | Next |
|---|---|---|---|
| #404 | CI: three screenshot shards on PRs | Reviewer OK @05149df7, in the merge queue | Check that it landed |
| #397 | A14.2 per-entity trace/events/contacts (#330) | Reviewer OK @b7d809e1, in the merge queue | Check that it landed |
| #378 | A14.1 render.pick (#333) | Dropped from the queue by a GpuPick validation error. Fix e2901eb4 reviewed clean; `ci:full` set | Confirm the GPU tier is green with validation and renders = noise, then queue |
| #395 | GI fix for NVIDIA (#389: the driver's negative `OpSRem` → `euclid_mod`; on-surface epsilon) | Reviewer OK on the code @7c77bda7; master merged after #387 | Confirm CI and renders, then queue |
| #403 | Release packaging (MPL-2.0 text, Windows .exe path, UTF-8 cargo metadata, packaging check in CI) | Draft. Release run 46869400077: Linux and macOS green (**the owner verified #323 on this Mac build**). Re-dispatch 46874821299 @e78f7508 proves Windows | Once green: ready → reviewer → queue |
| #405 | S11.3 headless present mode (offscreen virtual swapchain) | Draft; lavapipe byte-identical to Xvfb; proven on the Modal L4 | Ready → reviewer → queue. Unblocks #407 |
| #406 | S11.5 A: GPU test suite on a Modal L4 in CI, with lavapipe fallback | Draft; trust/secret guard (`check-modal-ci.py`), daily pacing and monthly caps, known-failure list | Ready → one reviewer for #406 and #407 |
| #407 | S11.5 B: CI screenshots on a Modal L4 (headless; = #406 + #405) | Draft; the repo variable `MODAL_SCREENSHOTS` stays **unset**. The first L4 run (runs/modal-l4/d56d28d4) exposed the async-capture race and the NVIDIA bugs | After #412, #410 and #411: a fresh L4 run → comparison sheets → **owner approves** → bless (branch `feat/modal-screenshots-bless`, not to merge without the owner) → set `replace`. The owner wants the CPU screenshot stage gone after that |
| #412 | Capture settle: hold the captured frame until async loads finish (#409, #408's frame side, part of #215) | Draft @e62e51c1. **CI red, known:** PathEncodingRule flags `path.string()` at src/app/capture_settle.cpp:69/73 (use `engine::core::path_to_utf8`) | Fix that, merge feat/ci-modal-screenshots (d0bff69e), L4 screenshot check, then review |
| #410 | Vista jobs: host-visible results before signalling (#408) | Draft | L4 verification, then review |
| #411 | Night IBL: barrier after env-bake step 0 (#388, high: night blown out on NVIDIA) | Draft; lavapipe green | L4 verification, then review |
| #414 | GI dark leak in gi-room (#413, owner-reported; probes buried at y=0 now relocate) | Draft, WIP; the main darkening is still open (the visibility/weight suspects are in the PR) | Continue |
| #400 | R28 parallax occlusion mapping (owner request) | Draft; see its Handoff | Finish CI/renders → before/after images for the owner → reviewer |
| #379, #380 | A14.2 Lua debug (#327), scene snapshot/diff (#328) | Drafts, CI green. **#379 now conflicts with master** in tools/quat-mcp/src/server/policy.rs; #380 merges cleanly | Continue after #378; merge master into #379 |
| #415 | A14.3 docs half of #383 (project.set wording) | New draft (feat/a14-383-project-docs-fix) | Ready → review |
| #306 | This file, LEARNINGS, ROADMAP (S11, R28, G21), FACTORY rules | Docs PR | Queue when the queue is quiet |

### Next steps (the owner's order)

1. **Fast PR feedback (owner's top priority):** land #404, then #405 → #406 → #407. Fix the NVIDIA rendering bugs (#412, #410, #411, then #390–#393). Show the owner GPU-vs-CPU sheets and get the re-bless. Switch `MODAL_SCREENSHOTS=replace` and drop the CPU screenshot stage, keeping lavapipe only as the fallback when the budget is exhausted or Modal fails.
2. Land #395, #378, #397 and #403.
3. GI quality #413/#414 (owner-reported), then the GI timings on an A10G (#285's "For the owner" captures, via headless profiling).
4. R28 POM (#400), A14 (#379/#380, then docs/mcp-coverage.md), G21.0 sim core (RTS, decisions in docs/design/rts.md).
5. Backlog burn-down in batches (see 10:25 below). The owner's decision on #367 (tonemapper) is still open.

### Modal (real GPU), for the new account

- The owner's Modal allowance is **$30/month** (plan credit, resets on the 1st); never exceed it. Spend so far in December: about $0.35.
- Add `MODAL_TOKEN_ID` / `MODAL_TOKEN_SECRET` (a) as the cloud **environment** variables and (b) as GitHub **Actions secrets**, **without trailing newlines** (a pasted newline broke CI on 2026-12-02; the code strips them now).
- Client: `pip install 'modal[api-proxy-support]'`. Runner: `tools/modal/gpu_tests.py` (on master since #387). The cost guard uses a monthly cap of $25 and a daily pacing cap. A session can only override the daily cap with the owner's approval typed **in that session** (a relayed approval is refused).
- Local GPU tests in a cloud container: `apt-get install vulkan-validationlayers`, then `engine_tests --require-gpu --validation`.

## cozy-builder (`quat3d/cozy-builder`, tools still reach it as `tomerab1/cozy-builder`)

- **cozy-builder#6 (G16.1 phase B)** merged 2026-11-30. The game runs on SDK v0.2.0 with its native module and player, seasons, and packaged smoke tests on three OSes. The id stays `io.github.tomerab1.cozy-builder`.
- **G16.2** starts after v0.3.0 is tagged and the owner says go. It needs #256's views, and #266 lets it drop the `content: mcp` and starless-night workarounds.
- **The orchestrator merges cozy-builder PRs** (owner, 2026-11-30), with the same rule as quat-3d.

## How the factory runs (owner's standing rules)

- **Merges go through the merge queue** (`enable_pr_auto_merge` with MERGE; a direct merge returns 405). Read `head.sha` right before queueing. After each queue wave, check every auto-merge PR against master's log: a run killed by a timeout drops the PR silently.
- **Render check before merge:** diff every row against master (mean abs + max). Explain every unintended row over ~2, or it blocks the merge.
- **One Reviewer session per PR.** If a review is overdue, check the session's status; the text may be stuck behind a blocked message.
- Workers never edit `LEARNINGS.md` or `STATUS.md`; lessons go in their PR body.
- **MCP parity:** a feature reachable from Lua, the editor or scene JSON ships with its MCP path in the same PR, or the PR says why not.
- Release tags are pushed by the owner. cozy-builder PRs are merged by the orchestrator.
- **Never spend the owner's free usage reset.** The orchestrator provisions workers itself (owner, 2026-11-30: "you provision agents that work on features based on the roadmap and your decisions"); at the usage warning level, at most ~4 workers at once, and idle sessions are reused for read-only work.
- S9 per-file registration (#129 / #158): components, inspectors, remote modules and tool groups live in their own files with `order` / `after`; never add to a central list.
- CI runners are the bottleneck, but durability comes first: push WIP at least every ~30 min (a push cancels the PR's previous run). Never use `[skip ci]`, and don't dispatch extra runs needlessly.

## Known issues

- #255 (now an R14 feature): grass hides rain puddles. Not a #183 regression: #183 un-buried grass that the old terrain had buried (see #183's body).
- #223: cloud streaks remain in `physics` (gone in `vista`); #157 flat cloud bases.
- #212: the cloud look pass, plus a faint 2-pixel checker in near dense clouds (from the #145 render check).
- #251: editor screenshots depend on the CI cache state.
- #237: macOS paravirtual GPU tests (KTX2 BC vs ASTC).
- #109: the macOS GPU test step is informational.
- #254: CLAUDE.md is out of date: it describes a core thread pool that does not exist (`OceanPrefetcher` and others use their own `std::thread`), and its repository layout shows the original design.

## Standing instructions from the owner

- 2026-12-03 ~11:55: **Usage budget.** Reviewers run on Sonnet (effort medium), and only for non-trivial PRs; the orchestrator reviews docs, CI-script and small PRs itself. New workers run on Sonnet, up to 5–6 active; existing Opus workers finish their current items, then stop. Worker check-ins no closer than 30 min apart; no exploratory side work. (Supersedes the 2026-12-02 20:50 "all new workers on Opus" rule.)
- 2026-12-03: **Screenshots stabilised before more blesses** (#518). Blesses only from branch `feat/modal-screenshots-bless`, regenerated, and only with the owner's approval of before/after images.
- 2026-12-02 20:50: **All new workers run on Opus 5.5** (effort high), not Fable; Fable stays only on the existing #414 GI session. **v0.4.0 prioritised:** workers on R24 decals (`feat/r24-decals`), R14.2 foliage (`feat/r14-foliage`), R16.2 buoyancy (`feat/r16-buoyancy`); R15.2 GI follow-ups start after #414 merges; #192 in a later batch.
- 2026-12-02 16:25: **GPU (Modal L4) allocation: merge-queue builds and master pushes only** (owner decision after the #407 review showed ~$0.056/run × 111–281 CI runs/day can't fit $30/month). PR runs keep lavapipe screenshots and GPU tests; in the queue and on master, replace mode runs the L4 with lavapipe only as the fallback.
- 2026-12-02 15:50: **#414's GI session runs on Fable 5.2** (owner, 15:50); superseded at 20:50 for new workers (Opus 5.5). **Every new Opus session (workers, reviewers) is created with effort `high`.** Running sessions keep their effort until they're replaced at a natural break.
- 2026-12-02 14:10: **Goal: remove the CPU (lavapipe) screenshot stage from CI.** Screenshots run on the Modal L4; lavapipe screenshots only as the fallback when Modal usage/budget is exhausted or Modal fails. **Push-notify the owner whenever there are new images to show** (comparison sheets, before/after).
- 2026-12-02: **Modal GPU credits: $30 per month (the plan allowance, resets on the 1st; owner confirmed 07:35); never spend more** (owner). The #387 guard: $25 default, $29 hard cap per month. MODAL_TOKEN_ID/SECRET are in the Default environment, so every session can read them. Only the orchestrator, or a session it starts for GPU work with a stated cap, uses Modal. Use `modal run` only, with function timeouts and no deploy/keep-warm, and log the cost of every run here. Ledger: two probes (`session_015P3uaJyDVQvTwYDyBz5Qum`, 3 L4 runs; `session_015P3uaJisnY6XAyN2VKqZPQ`, 1 L4 run), **< $0.06 total, about $29.94 left**. **Result: Modal's L4 runs NVIDIA Vulkan 1.4** (driver 620.70.06), with dynamic_rendering, sync2, descriptor_buffer, mesh_shader and ray tracing, once the image has the glvnd/EGL libraries (`libglvnd0 libgl1 libglx0 libegl1 libgles2 libx11-6 libxext6`). Instance and device creation are verified; a real draw under gVisor is not yet. Owner OK'd the runner (07:00): **PR #387** (`session_015P3uaLq1BeNzk2eygge4hL`; reviewer `session_015P3uaJfZ7QfgM9vSpBcmCN`). First real-GPU run, at 07:20 on an L4: 452 pass and **16 fail only on NVIDIA**; validation is clean, and lavapipe passes all 471. Filed: **#389 (high) GI ignores occlusion** (8 GpuGi tests; it blocks the GI timings; worker `session_015P3uaJLabBZFaGz8KBPzW8`, Modal cap $1), #388 night IBL, #390 instance LOD, #391 cloud-noise bake, #392 terrain height, #393 PBR blue +3 %, plus the #237 half-float ULPs. NVIDIA on Modal has no VK_EXT_headless_surface, so profiling needs an offscreen present mode (issue to follow). Modal spend this month: **$0.037**.
- **2026-12-01: the orchestrator may cancel superseded CI runs** (owner's permission, given in chat). Allowed: merge-queue builds for an entry that was removed or rebuilt, and PR runs for a head that is no longer the PR's head. Never cancel the newest run of a PR, a live queue entry's current build, or a master push run, which publishes the screenshot baselines. Workers don't cancel runs.

- Keep `src/main.cpp` thin — new features get their own modules (S7).
- No very long files: aim under ~600 lines per `.cpp`, split past ~1000 (S8).
- Tests in GoogleTest under `tests/`; no new `run_*_self_test()` functions.
- Behaviour/shader node editors use `imgui-node-editor` (thedmd, vcpkg port).
- Use compute shaders wherever data-parallel work can move to the GPU (CLAUDE.md "GPU compute first", ROADMAP R10).
- Keep `README.md` human-readable and current; keep this file current.
- `tools/quat-mcp`: idiomatic Rust built on well-known crates (rmcp, serde, schemars, thiserror/anyhow, tokio-util codecs, tracing, clap) — never hand-roll what a standard crate does.

## Blockers

- **CI runner capacity (2026-12-01, owner action).** Nothing merged from about 14:00 to 16:25. Every merge-queue entry runs a full macOS job, and with about 6 queue builds plus PR runs, GitHub cancels macOS jobs ("not acquired by Runner of type hosted"). A cancellation drops the PR from the queue (#323 twice, #340 once). The orchestrator re-queues infra drops. **Owner levers:**
  - set the `master` ruleset's merge-queue "Maximum pull requests to build" to 2;
  - add macOS capacity: a larger plan, or a self-hosted runner such as the owner's M2.

  Owner (2026-12-01) approved lighter macOS work on PRs: the macOS job runs on a PR only for macOS-relevant paths, and always in the merge queue and on master (added to PR #349 with the #348 tool cache; verify on the first renderer-only PR run after it lands). The queue-concurrency setting and a self-hosted M2 runner are still the owner's to do.
  Workers were told to push only when they need a CI result. #348 (cache pinned tools) cuts per-run downloads and the HTTP 618 failures.
- **2026-12-01 19:52:** #292 (R14.1 wet ground) merged; #314, #322 and #285 were told to merge master. **At 05:35:** queue #375, #377, #285 (GI; renders = master + new gi-room rows). Auto-merge on #371. #372 re-merging master (list conflicts with #373/#374). Reviews: #378 clean (render confirm pending), #366 started, #382/#384 not ready yet. **#361 root cause found by #362's watchdog:** a basisu job-pool deadlock inside libktx's KTX2 encode (terrain-layer cook test); worker `session_015P3uaKAwwGKCs5kVBmnPbi` on `fix/ktx-basisu-deadlock-361`. Auto-merge set (join on green CI): #357, #373, #374. #285 needs a master merge (conflict with #352 in mesh files). #323 merged 22:08 after 4 macOS-capacity drops. **Windows test hang #361 (high):** engine_tests_cpu hangs right after the ACL clip-compression tests, intermittently (#313 at 13:33, #285 at 20:42); worker `session_015P3uaMfPWoNkUcgpktf2ZQ`. Re-run Windows on a PR when it shows that signature. #323 has been dropped 3× on macOS capacity, re-queued each time. At 19:30 the 18:50 queue builds were past macOS and Linux tests and waiting on Windows (~35 min) and the screenshot shards. Those obsolete queue builds finished on their own by 21:35 (the orchestrator may now cancel superseded runs; see Standing instructions). **Ready behind them:**
  - #314 (merges master after #292; it conflicts in `scripts/ci-screenshots.sh`);
  - #313 and #322 (CI);
  - #315 (CI on c0daff56).

- **Release tags:** only the owner can push them (v0.3.0 next).
- **Merge-queue latency:** the full tier takes ~2 h per PR on Linux (#270).
- **Usage:** the new account's 7-day limit read "allowed" on 2026-12-01. Four workers run; drop to the ~4-worker cap at the warning level.
- **Local builds in cloud sessions:** vcpkg needs `codeload.github.com`, which the proxy may refuse. A no-vcpkg build works for most targets (`~/deps/build-local.sh`; see the #181 notes). CI is the source of truth.

## Starting fresh on a new account

Cloud sessions, their IDs, containers and scheduled tasks do not carry over; only the GitHub repos do. To resume:

1. Read, in order: `CLAUDE.md`, this file, [`LEARNINGS.md`](LEARNINGS.md), [`FACTORY.md`](FACTORY.md), [`CYCLE.md`](CYCLE.md), `ROADMAP.md`, and [`RELEASING.md`](RELEASING.md) before any release work.
2. List the open PRs and issues, with the GitHub MCP tools or REST (`repos/quat3d/quat-3d/pulls?state=open`). Do the same for cozy-builder.
3. Resume each PR from **its branch and its PR body**. Every body has "Verified", "Open" and usually "Handoff" sections. Renders are on the `ci-screenshots` branch under `runs/pr-<n>/<sha>/`.
4. Run one worker session per PR you resume, and one Reviewer session per PR that needs a review.
5. Recreate the scheduled tasks from [`FACTORY.md` "Scheduled tasks"](FACTORY.md#scheduled-tasks): the orchestrator check-in hourly; Scanner and Visual QA **every 4 hours**, at most 2 issues of medium+ severity per run, low ones into `[papercuts]` issues.
6. Set up Modal as in "Modal (real GPU), for the new account" above before any GPU work. Keep worker concurrency at about 4 when usage is at the warning level.
7. Old-account session IDs in this file and in PR bodies are history only; they can't be messaged from a new account.
8. Render checks before queueing: `scripts/orchestrator/render_diff.py` and `compare_sheet.py` (see their README).


## Log (2026-12-02)

- 2026-12-02 09:35: **Release packaging has been broken on master since 2026-11-30, unnoticed** (the owner's Mac test build, run 46843004056, failed). Mac and Linux are missing packaging/licenses/spdx/MPL-2.0.txt; on Windows, fetch-polyhaven `--cook-with` lacks `.exe`. Worker `session_015P3uaLAXQxC5gXkcurjAEj` on `fix/release-packaging` also adds a packaging check to CI. Once its CI is green, the orchestrator dispatches release.yml on that branch for the owner's #323 Mac test.
- 2026-12-02 09:36: **Owner: top priority is fast PR feedback ("don't want to wait 60 mins for a PR").** S11.3 headless present (#394): worker `session_015P3uaJ2jY85ZRGLkDS6sfv`, `feat/s11-headless-present`, Modal cap $0.50. S11.5 step 1 (three PR shards plus a tighter render classifier): the Modal runner worker `session_015P3uaLq1BeNzk2eygge4hL`, `feat/ci-faster-pr-screenshots`. Then step 2: screenshots and GPU tests on Modal in the merge queue.
- 2026-12-02 09:45: **Owner chose: CI screenshots on a Modal GPU** (S11.5 step 2), top priority with S11.3. The Modal runner worker does Phase A (GPU tests in CI now) on `feat/ci-modal-gpu`, then Phase B (screenshots) once #394 lands. **Owner action pending:** add Actions secrets MODAL_TOKEN_ID / MODAL_TOKEN_SECRET.
- 2026-12-02 10:00: S11.5 Phase A is draft **#406** (feat/ci-modal-gpu, stacked on #387): GPU tests on a Modal L4 in CI, with every failure mode falling back to lavapipe and the daily pacing cap. The owner has added the Actions secrets. Incident: a crash loop of about 10 min (≤ $0.29) on the first run, now fixed with a client deadline. Policy: block only on failures beyond `tests/gpu_known_failures.txt`, and not required until a clean day. #404 (three PR shards plus classifier) is back with its worker for 3 classifier holes.
- 2026-12-02 10:25: **Backlog control (owner OK).** Scanner and Visual QA now run every 4 h (cron changed; the new rules are in FACTORY.md and were sent to their sessions, because a routine's prompt can only be edited from its own session): ≤ 2 issues of medium+ severity per run, and low-severity findings go into rolling `[papercuts] <area>` issues. Reviews file one follow-up issue per PR. Label `backlog` is on the 80 open non-bug issues, so the open *bug* count is the health number. Cleanup closed #156, #159, #166, #226, #325 and #402 (dupe). **Next once worker slots free:** batch-fix workers, e.g. remote/net hardening (#71, #75, #249, #385) and build papercuts (#101, #213, #241, #194).
- 2026-12-02 10:35: Queue: #378 building, #387 queued. Auto-merge set: #404 (Windows re-run pending). #395 and #397 waiting for CI and render checks (reviewer-OK). S11.3 headless is draft **#405** (byte-identical headless vs Xvfb on lavapipe; remote and profile headless OK). S11.5 Phase B is draft **#407** (= #406 + #405): GPU screenshots on a Modal L4 run **alongside** lavapipe until the owner approves GPU references, then a repo variable switches them to replace the shards. Assets go into a hashed Modal image layer rather than a 0.6 GB upload per run. Packaging fix #403 and R28 POM #400: CI running.
- 2026-12-02 11:40: The queue dropped **#378** (GpuPick validation error, an unaligned copy offset; GPU tier is queue-only), taking #387's first attempt with it; #387 was re-queued at 10:59. The A14 worker is fixing #378 with ci:full. **#397** queued (renders = known noise; no GPU code). #404 in the queue. The GPU batch worker (`session_015P3uaJLabBZFaGz8KBPzW8`) has drafts #410 (vista host-read barrier), #411 (#388 env-bake barrier), #412 (capture-settle: the async-load race behind most L4 screenshot "bugs") and is working on #413 (owner-reported GI dark leak). Its L4 verifications wait for the owner's direct approval in that session, or the UTC reset.
- 2026-12-02 11:55: **Owner verified #323 on macOS** (Retina + 2 Dells): the DPI/font crash is fixed. The owner's "2-minute Mac check" item is done.
- 2026-12-02 12:00: **Factory stopped for the account move.** Confirmed stopped, all pushed, no reminders left: #405 (196b5d6a), #403 (e78f7508), #400 (c530a215), #406 (74e93c66), #407 (cf47c24d), the bless draft (06ee3920, no PR), the A14 branches (#378 e2901eb4, #397 b7d809e1, #379 aedf9908, #380 2b57e124, #415 c6d51b77), and the reviewers for #378, #387 and #395. The verdicts on #378 and #395 are posted as PR comments. #397 and #404 are in the merge queue.
- 2026-12-02 12:05: The GPU-fix worker stopped last, with everything pushed and Handoffs written: #395 7c77bda7, #410 d920086b, #411 c65e5cc8, #412 e62e51c1 (CI red: path_to_utf8, see the table), #414 4380bf7b (#413 diagnosis: pillar 0.081 vs 0.136 against the dense reference, Chebyshev ruled out, next suspect the 0.5 m voxels vs 0.3 m walls). **All sessions are now stopped; nothing is running on the old account.** Modal spend for December: about $0.35 of $30.
- 2026-12-02 14:05: **Factory resumed on the new account** (orchestrator `session_01EzvFJjKtQS4jA7RFjNzhXR`, docs on this branch, #306). Since the stop, **#404** (three PR screenshot shards), **#397** (A14.2 trace/events/contacts) and **#387** (Modal runner) merged; the queue is empty. #378 is green at e2901eb4 with the validation GPU tier and renders = known noise (ready to queue). #395: renders = noise; `ci:full` added for the validation tier. Dirty (need master merges): #405, #410, #411, #412, #414, #403, #379. Workers: S11 pipeline #405→#406→#407 (`session_01EzvFJiwps1gvwjQTm58sqP`, Modal cap $1.50); NVIDIA fixes #412/#410/#411 then #390–#393 (`session_01EzvFJhxbUHphiFxpAwN1vo`, $2.00); #403 packaging (`session_01EzvFJgaVtuWV1S4wKsqTtY`, $0); GI leak #414 (`session_01EzvFJiERi5ictRN4AMjU4p`, $1.00). Scanner `session_01EzvFJj5DN6YgUN6srKqudx` (every 4 h at :32) and Visual QA `session_01EzvFJgpUXesMTL8xnHHABz` (every 4 h at :05) recreated; orchestrator check-in hourly at :33. Owner added MODAL_TOKEN_ID/SECRET to the Default environment at ~14:04. **Blocked on the owner:** this session's permission classifier refused enabling auto-merge (queueing), and the proxy refuses the Actions secrets/variables API, so `MODAL_SCREENSHOTS=replace` must be set by the owner.
- 2026-12-02 14:30: Merge queueing approved by the owner in chat; **#378 queued**. #410 closed (master's ComposeJob already has the host barrier); #411/#412 superseded by **#420** (#388) / **#419** (#409). New: **#417** (#390, test bug: draw-count path leaves stale tails), **#418** (#391/#392, FMA contraction vs CPU references → strict_float), **#421** (#393 per-channel diagnostic). #406 found CI's Modal job always fell back (`modal` not on PATH). Modal: `api.modal.com` added to the Default environment's allowed hosts (the proxy refused it); the orchestrator session sees both tokens; month spend $0.23 (report lags). Sessions started before ~14:25 have an empty MODAL_TOKEN_SECRET. Scanner run 1 (rhi): no issues, papercuts #416. Visual QA run 1: no new issues.
- 2026-12-02 15:35: **Queue:** #378, #415 (docs, review 0 blocking), #405 (S11.3 headless, review 0 blocking, follow-ups #423). **L4 (orchestrator, ~$0.05):** #420 6/6 pass, #417 8/8 pass, #418 2 fail → re-cut to fix #391 only (UNORM16 store rounding + FMix; derived 2^-19 contract), #392 gets deterministic sin/cos/pow shared CPU/GPU on `fix/392-vista-det-trig` (orchestrator decision: the derived bound would be several cm). #395: Windows failure was the 1.4.321 layer putting the VUID only in pMessageIdName; fixed in device.cpp's debug callback (bc37f66b). Workers 7: S11 (#406/#407), NVIDIA (#417–#421, #392), #403, #414, #395-Windows, A14 (#379/#380), R28 (#400). **Environment (owner-approved):** allowed hosts api.modal.com, input-plane.us-east.modal.com, codeload.github.com, productionresultssa0–19.blob.core.windows.net (Actions artifacts). Running containers may not pick up new hosts; new sessions do. **Watchdog:** `scripts/orchestrator/watchdog.py` runs in the background in the orchestrator session. **Runners are now a bottleneck as large as rendering:** #405's PR run 1 h 18 min, 34 min of it waiting for a runner; macOS jobs cancelled for capacity on #395, #406, #414, #418. Owner levers listed in Blockers (queue build cap 2, self-hosted M2).
- 2026-12-02 15:50: Queue: #378, #415, #405, #403. #419 ready (review running). #425 opened for #392 (deterministic sin/cos/pow, bit-identical CPU/GPU). Render-diff pitfall: `runs/master/61f907a3` is the newest row in index.tsv but 20+ commits old; diff against the run matching the PR's merge base.
- 2026-12-02 18:35: **GitHub Actions outage since 16:26 UTC** ("Incident with Webhooks and Actions", mitigation applied 18:23, recovering): jobs were cancelled externally 16:36–16:52, many pull_request events never created runs, ~18 runs stuck queued. **After recovery:** dispatch ci.yml for heads with no run (#379 0add0d59, #406 c3425d9b, #407 8a2c78a9, #414 94e84073, #427 540246f1, #438, #439), full re-run (not re-run-failed: attempt-named artifacts, fixed in #440's branch) for #425 run 46918064792 and #419 run 46919651127, re-run master's push run (c6c561bb published 0 images, #440), re-queue anything the queue dropped. **Merged today:** #378 (render.pick). **In queue:** #403, #405, #415, #420, #395. **Clean reviews, queue when green:** #379, #380, #417, #427, #432. **In review:** #414 (GI, Fable 5.2 worker; owner sheet docs/images/gi-room-413/owner-sheet.png sent to the owner), #406/#407 (round 2 pushed; owner: Modal only for merge_group + master, queue+master as is). **New PRs:** #417–#421 (NVIDIA fixes; #393 solved as UNORM8 ties, test-only), #425 (#392 deterministic vista trig; CPU/GPU bit-identical locally), #429 (remote/net batch), #432 (#385 confined open), #438 (build batch), #439 (#435 reflected bindings), #427 (ci:full helper), #440 fix pending (empty runs + re-run artifacts). Closed: #410 (redundant), #411/#412 (superseded). Owner decisions pending: GI probe spacing in small rooms (adaptive vs default vs per scene); #367 tonemapper. Workers (11): S11 CI, NVIDIA, Fable GI, A14, R28 #400, remote/net, #435, build batch, (#395 Windows done, #403 done). Modal December spend ≈ $0.30.
- 2026-12-03 02:25: **Overnight progress.**
  - **Merged since 18:35:** #403, #420, #395, #415, #380, #417, #418, #421, #429, #306.
  - **In the merge queue:** #425, #432, #439 building, then #379 (re-queued after an apt-mirror hang ejected it at 01:26), #405, #406, #446, #414, #419, #438, #456, #452, #467.
  - **Ready next:** #458 (Windows GPU in 3 shards fed from one build, worst shard 517 s vs 1776 s; waiting for #425, it conflicts on DEVELOPMENT.md). #400 (R28 POM: L4 18/18 after the decode snap, reviews clean; ticking R28 now #306 is in). #453 (R24.1 decals: reviews clean after B1; needs CI plus the master merge after #458).
  - **v0.4.0 in flight:**
    - #455 R14.2 foliage (L4 10/10; wind costs 0.008 ms at 50k on the L4). Waits on the owner's look decision (wind vs calm) and on thickness transmission, moved here from R14.5.
    - R16.3 wave-relative hydrodynamics (branches pushed, PRs after #452).
    - G21.0 RTS sim core stack #456→#461→#462→#463: all reviewed clean, golden hashes match on Linux, Windows and macOS.
  - **New:** #467 (#450 exact cloud-noise bake, L4 3/3, queued), #468 (#465 cache-restore retries + #470 apt timeouts).
  - **Issues filed:** #457, #459, #460, #464, #466, #469, #471.
  - **Owner decisions open:** #455 foliage look (wind as shown vs capped "calm" bend), #442 GI probe spacing, #367 tonemapper.
  - **Modal December spend:** about $3.80 of $30.
- 2026-12-03 08:20: **Morning.**
  - **Merged since the 02:25 entry:** #425, #432, #414, #419, #456, #379, #452, #467, #458, #472, #446, #475 (master ee4e0a37). #439 left the queue to wait for #438.
  - **In the merge queue:** #400 (R28 POM), #406 (S11.5 Modal GPU in CI), #474, then #405, #453 (R24.1 decals), #481 (cache retry), #493 (Modal `--also-run-disabled`).
  - **Ejected at 08:15:** #476, a semantic conflict with #379's new test (`-Wmissing-braces`); back with the remote/net worker.
  - **Ready next:** #461 (G21.0.2, re-run of the flaky port test green), then #462/#463 retargeted. #485 (port fix) now #475 merged. #407 after #406 (conflicts with #446).
  - **In review:** #486 R15.2.1 (2 blocking: media lookup leaks through walls, GPU lookup untested), #491 R15.2.2 toroidal voxels (L4 25/25), #489 cloud bounds (L4 9/9).
  - **New:** #490 (#448 Metal gully probe: the gully filter differs on 61 368/65 536 inputs, vista_detail exact), #492 (A14.1 renderer-drawn debug overlays), #497 (#496 particle tests exact on NVIDIA), #498 (A14.2 Lua breakpoints/watches).
  - **Owner decisions open:** #455 foliage look, #442 GI probe spacing, #367 tonemapper.
  - **Modal December spend:** about $5.4 of $30.
- 2026-12-03 14:45: **Afternoon.**
  - **Merged since the 08:20 entry:** #474, #400 (R28 POM), #481, #493, #489, #461 (G21.0.2), #499 (docs), #485, #438 (build batch), #476, #506 (master ba182009).
  - **In the merge queue:** #482 (R16.3a buoyancy), #492, #497 building; then #486, #490, #491, #498, #502, #505, #513, #462 (G21.0.3), #517, #519, #521 (owner's `.claude/settings.json`).
  - **Ready next, waiting on CI:** #405 → #406 (S11; master merged after #438, ceb21c8c / 6617e2a3), then #407. #439 (reflected bindings, 3872eaf7). #516 (net e2e, b75de558 after a mutation run caught by 5 unit tests and both e2e phases). #463 after #462. #483 after #482.
  - **Held for the owner:** #518 (screenshot stabilisation: editor captures pinned and bit-identical across runs; the vista noise is not explained by the runner CPU (same-host runs still differ), so it goes to a follow-up issue) needs a re-bless of the editor rows and maybe more. #453 (R24.1 decals) waits for #518. #455 (R14.2 foliage) waits for the current/calm pick, then a season-summer re-bless; its merge moved the foliage shading model to the albedo alpha (reviewed clean). #524 (R24.2 clustered decals, draft on #453).
  - **Workers:** Sonnet: #518 screenshots; CI/test reliability (#427, #522, #520, #494); A14 follow-ups (#510, #511, #514, #515). Opus, finishing their items then stopping: S11 (#405–#407), G21 (#463), decals (#453/#524), foliage (#455), net (#516), reflected bindings (#439), buoyancy (#482/#483). Modal caps: $0 for every new worker.
  - **Issues filed:** #522 (macOS profiler-test flake), #523 (auth timeout default).
  - **Owner decisions open:** #455 foliage look; #523 auth timeout (5 s default vs 30 s); the #518 re-bless; merge-queue build limit (3 → 5, then 6 after #518); #442 GI probe spacing; #367 tonemapper; v0.4.0 and v1.0 scope.
- 2026-12-03 19:05: **Evening.**
  - **Merged since the 14:45 entry:** #482 (R16.3a buoyancy), #492, #497, #486 (R15.2.1), #491 (R15.2.2), #490, #513 (R28 follow-ups), #519, #505 (A14 playtesting), #517 (apt retry), #521, #462 (G21.0.3), #525 (docs). Master 0206c73d.
  - **In the merge queue (FIFO, 3 groups ≈ 1 h each):** #427, #526, #527 building; then #528, #405 (S11.3), #518 (look-target stabilisation; editor rows re-blessed with the owner's approval), #439 (reflected bindings), #498, #530, #516 (net e2e), #502, #536 (#504 GI regression test), #535 (#501/#491 follow-ups), #532 (#479 confinement follow-ups).
  - **Ready next:** #463 (G21.0.4, retargeted to master at a823209b, waiting on CI). #483 (R16.3b hull foam) and #495 (GI) after #439 merges. #453 after #518. #406 → #407 after #405. #531 (cache-restore bounds, re-merged on #517).
  - **Drafts in progress:** #534 (capture determinism, #529), #537 (A14.1 follow-ups), #538/#539 (net follow-ups #477/#488), #524 (R24.2).
  - **Closed:** #533 (invalid: the ocean-buoyancy change was #482's intended look). #504 retitled and parked behind #442: the tracer does not leak through thin slabs (#536 pins that); the ~6 % is moments filtering.
  - **Workers (Sonnet):** A14, CI reliability (#531), GI (#495 waiting), security/net (#477, #488), determinism (#534). Opus workers finish their items and stop: S11 (#406/#407), G21 (#463), buoyancy (#483), decals (#453/#524), foliage (#455), reflected bindings (#439).
  - **Owner decisions open:** queue build limit 3 → 5 (the queue is the bottleneck: ~4 h backlog); #455 foliage look plus season-summer bless; #524's optional decals-courtyard re-bless; #523 auth timeout; #442 GI probe spacing; #367 tonemapper; v0.4.0 and v1.0 scope.
- 2026-12-03 21:55: **Late evening.**
  - **Merged since 19:05:** #526, #427, #527, #528, #405 (S11.3 headless present), #518 (look-target stabilisation), #439 (descriptor bindings from reflection; closes #435), #498 (A14 Lua breakpoints), #530, #536, #535, #532, #540 (docs). Master cf2e4827.
  - **In the merge queue:** #463, #538, #539, #542 (GI probe-spacing warning, #442), #547 (macOS quat-mcp `closed_port` fix) building; then #531, #549 (#495 items 2/4/6), #483 (R16.3b hull foam), #406 (S11.5 Modal GPU suite: first merge-queue run on the real budget), #453 (R24.1 decals). Auto-merge set, waiting on CI: #516 (re-merged by a fresh worker), #502.
  - **Ready next:** #524 retargets to master after #453. #546 (S11.6 frame sequences) after two review fixes (fail on a missing output directory; an end-to-end frame-equality check). #407 → #548 after #406. #543 after #516/#538/#539.
  - **Drafts:** #534 (capture determinism: one more run with converge logging and runner CPU in shard metadata), #544 (QUAT_TONEMAP override; macOS compile fix), #550 (#495 item 5, lit particles), #551 (A14.2 #498 follow-ups).
  - **Issues:** #522 reopened (wall-clock flake again; fix with an injected clock).
  - **Owner decisions:**
    - Queue build limit raised to 5.
    - #523: 30 s auth timeout plus a pending-peer cap (#543).
    - #442: per-scene probe spacing, the rule of thumb and a warning, with R15.2.5 for adaptive spacing.
    - **#367: PBR Neutral becomes the default tonemapper; AgX ruled out.** A worker switches the default after #544, checks the night and dusk exposure per scene, and sends before/after images; the re-bless needs the owner's "bless".
    - #455 wind: the owner keeps the current wind; a video of it on Modal comes via #546 + #407 + #548.
  - **Still open for the owner:** the #455 season-summer bless (before/after sent 21:00), #524's optional decals-courtyard re-bless, v0.4.0 and v1.0 scope.
- 2026-12-04 00:00: **Night (owner asleep from about 23:00; the orchestrator keeps driving).**
  - **Merged since 21:55:** #538, #463, #542, #547, #531, #549, #483 (R16.3 complete), #406 (S11.5 Modal GPU job), #552 (docs).
  - **In the merge queue:** #502, #516, #537, #544, #550 (lit particles take the GI ambient once per particle; reviewed, render diff clean). Auto-merge set: #551 (A14.2 breakpoint follow-ups).
  - **Waiting:** #453 (merged master after a conflict; CI), then #524 retargets. #407 (rebuilt on master after #406) → #548. #543 after #516. #534 drops its converge machinery (it never ran on vista) and keeps the CPU metadata; the vista flake follows the runner CPU (evidence on #529). #546 waits for green.
  - **New issue #554:** on the Modal L4, 183 of 559 GPU tests fail. Renders read back empty: the depth background is never 1.0, so only z <= 0 geometry survives. It reproduces on two bundles and back to 2 Dec 10:27, so it is not R28. A Sonnet worker is on it (Modal cap $0.50, about $0.08 spent); #555 (draft) makes read-back asserts print what they read. The modal-gpu job is not required, so merges continue.
  - **#455 wind video:** rendered on an L4 (6 s, 1280x720, $0.008) from `scratch/455-wind-video` and sent to the owner.
  - **Owner decisions (23:00):** "Bless #455 now" (season-summer only). The worker prepared the one-file bless. **Held:** which branch it goes on (#455's own `feat/r14-foliage`, recommended, or `feat/modal-screenshots-bless` per the bless rule); the owner decides.
  - **Still open for the owner:** the #455 bless branch; #553 (PBR Neutral default; before/after sent 23:40): the re-bless of every row, and warm sunlit snow failing the mountain-forest near-white check (relax the check, desaturate that scene's sun, or raise exposure); v0.4.0 and v1.0 scope.
- 2026-12-04 04:30: **Night, continued.** Merged #543 (auth timeout + pending cap), #534 (capture determinism, meta.txt), #546 (frame-sequence capture), #559 (GI follow-ups), #453 (R24.1 deferred decals), #558 (#522 injected profiler clock), #407 (S11.5 Modal screenshots; dormant until `vars.MODAL_SCREENSHOTS` is set). #557 (A14 anim state machine; the `enter()` clip-restart regression fixed with tests) is queued. #524 (R24.2 clustered decals) was retargeted to master, reviewed (no blockers; follow-ups in #561), and its fixes are in CI. #548 is being retargeted to master. #554 (183 NVIDIA failures): the L4's G-buffer depth reads 0 before any draw (the draw path, cull and read-back are fine). The worker is bisecting from the first L4 run (c9b62a13) through scratch draft PRs #562/#563 (never merged), with a Modal cap of $0.40 for #554. Owner decisions still pending: #455 bless branch, #553 PBR Neutral bless and warm snow, v0.4.0/v1.0 scope. New issue: #560 (editor UI for the audio mix, backlog).
- 2026-12-04 08:40: **Morning.**
  - **Merged:** #548 (Modal frame-sequence video tool), #524 (R24.2 clustered decals), #566 (#466 navmesh span height), #568 (Modal CI reasons name the failure, never quote it; fixes #565), #571 (#370 bounded print lock in the stack-dump handler), #567 (A14 `view.record` / `view_record`, with cancel and deadlines).
  - **In the queue:** #574 (#512 GBuffer varyings per variant), #575 (#561 decal follow-ups: forward-apply GPU tests, deterministic overflow, cull cost).
  - **Green, held for the owner:** #569 (#487 CSM in the transparent pass). The `gi-room-media` rows change: the pane is now correctly out of the sun. The dark band on it is a pre-existing GI step (#572) that the full sun used to hide, and the 94 % pixel change is auto-exposure. Re-bless is the owner's call.
  - **#554 (183 NVIDIA L4 failures):** the bisect showed that c9b62a13, the code of the first L4 run, now fails too. So something in the environment changed, not the engine. The harness diff shows no change to the loader or ICD. L4 probes: depth clears to 0.75 and 1.0 (sampled or not, through the graph's barriers), `vkCmdClearAttachments`, `vkCmdClearDepthStencilImage` and a colour clear all read back correctly. MeshPass's own depth still reads 0, even with an empty draw list, where no cull pass runs. Next probes (efb52b78): depth beside the six G-buffer colour attachments, with and without STORAGE usage. Modal spend so far for #554 is about $0.17 of its $0.40 cap.
  - **Owner asked for** the #455 wind on real CC0 trees. The video is on `scratch/455-wind-trees`, rendered on lavapipe for $0. The cooked Poly Haven GLBs carry no foliage block, and the cook manifest has no way to add one, so real assets get no wind yet. A follow-up for #455 is needed.
  - **Workers:** #554 bisect, #487 (idle; #570 next once #569 merges), #512 and #561 (done once their PRs merge), GI thin surfaces #572 → #504 (new), #455 video (idle).
  - **Follow-up issues filed:** #572, #573, #576, #577, #578.
  - **For the owner:**
    - decisions on the #455 bless branch, the #553 PBR Neutral bless and warm snow, the #569 re-bless, and the v0.4.0/v1.0 scope;
    - delete the scratch branches `scratch/554-bisect-382`, `scratch/554-base-382` and later #562's (the proxy refuses branch deletes).
- 2026-12-04 12:40: **Midday.** Merged #583 (#541 Windows confinement: junctions, in-root absolute links, 8.3 aliases), #585 (#560 Scene panel: audio bus volume/mute). #582 (#573 view.record: reply after polled writes, disk check) is queued. Closed #465, #470, #494 (already fixed on master by #481/#517/#528). **Owner decisions:** #455 ships sway-only (`foliage.detail_scale` default 0; flutter/branch rework is #584), bless approved; #553 PBR Neutral approved (salmon-to-peach clouds accepted; the mountain-forest near-white check is redefined, its region re-target is #589); #569's look is approved **except the dark band on the amber pane**, which is #572, so #569 waits for #572's fix. **Blesses** use `scripts/look_targets.py bless --run runs/pr-N/<sha>` on the PR's branch; `feat/modal-screenshots-bless` is only for the L4 references. **#554:** creation order is the variable (depth created after the colour attachments reads 0, the colour clear value; depth first passes); barrier plan clean on lavapipe and L4; the allocation-overlap test (c10f5a42) is in CI; worker spend ≈ $0.21 of $0.40. **#572** (draft #588): the pane isn't voxelised, so probe classification switched off all 8 probes above y 1.45; the orchestrator asked for classification to count blended/transmissive AABBs instead of a sphere-mean fallback (1.4–1.75× over). **New PRs:** #586/#587 (G21.0b RTS map bake + remote/MCP/Lua; review raised crafted-file validation, now fixed in dc5bc6b1), #588 (#572), #590/#592 (#469 decal follow-ups), #591 (#480 vista guard). Workers: #554, GI #572→#504, #487 (holds #569, now #529), #469, #480, G21.0b, #455, #367/#553.
- 2026-12-04 14:40: **Afternoon.** Merged #586 (G21.0b.1 RTS map format), #588 (#572: probes within one spacing of a blended draw's world box stay active; the sphere-mean fallback is gone), #590 (#469 decal follow-up; the second, #592, is queued), #591 (#480 vista guard), #593 (docs), #595 (#500 cloud-noise follow-ups). **#554 (#594):** the L4 driver reports 1 KiB alignment and no dedicated preference, so the failing depth placement (offset 26624) was legal; dedicated memory for colour/depth attachments (VMA/NVIDIA guidance, ungated) took the full L4 suite from 183 to 24 failures, all in volume/cloud/froxel suites that write 3D storage images. The next L4 run (~16:14, guard-paced) probes 1 KiB / 4 KiB / 64 KiB placements: a 64 KiB minimum alignment becomes the policy if it suffices, otherwise dedicated storage/3D memory gated on NVIDIA. May be the Modal sandbox rather than the driver; not testable on bare metal here. Worker spend ≈ $0.27 of $0.40. **#504 (draft #597):** not #572's cause; a probe above the thin roof sees it at ~62° and the filtered moments' mean lands short of the point, so Chebyshev accepts it (5.8% of sky indoors). A spacing-based distance clamp + variance cap brought it to 2.75%; Lauritzen's light-bleeding reduction is next, then a near-side visibility channel if needed. Not closed as a limit. **#529 (#600):** async world-solve/far-field/probe jobs landed on a timing-dependent frame and the cloud history + TAA amplified it; `async_lockstep` consumes them on a fixed poll under `QUAT_FIXED_DT` only; CI Determinism re-renders vista bit-exact. **#599 (#601):** scatter-curves order from `instance_cull.slang`'s atomic slot; deterministic rank + per-chunk scan. **Held:** #455 (green, but 52 master merges behind; worker merging master), #569 (re-render after #588 for the owner's re-bless), #553 (worker blessing from runs/pr-553/764327ed). New issues: #598 (ocean/precip/particles/fog have no lit box; the 128 cap keeps the *farthest* boxes because transparent draws are back-to-front), #599. #587 retargeted to master after #586.
- 2026-12-04 18:40: **Evening.** v0.4.0 scope locked by the owner (#607). Merged #455 (R14.2 foliage), #600 (#529 async lockstep), #602 (#596 decal test gaps), #594 (#554: dedicated memory for render targets; 159 of 183 L4 failures fixed), #607. Closed #555/#562 (#554 diagnostics; branches for the owner to delete: `diag/554-depth-report`, `scratch/554-*`, `scratch/455-wind-video`, `scratch/455-wind-trees`). **Queued:** #569 (transparent CSM; same rows as the owner-approved run), #587 (G21.0b.2 rts.map over remote/MCP; G21.0b complete), #597 (#504 roof leak; one corner point reads 1.72 of the path tracer, bound 1.9, to be brought under 1.33 in #442), #601 (#599 deterministic cull order). **Waiting on the owner:** #553 PBR Neutral: bless foliage-backlit, foliage-frontlit, season-summer (sheet sent ~17:30; season-summer moved only through #455's trees). **In flight (v0.4.0):** #612 R24.3 decal receiver bit in the SV_Target3 shading byte + emissive decals (review: per-entity flag is MaterialOverride, docs to match; glow sign must visibly emit before the owner sheet); #614 R14.4.1 biome recipes + CPU reference + cross-tile competition (review follow-ups), R14.4.2 GPU placement in 128 m camera blocks bit-exact with the CPU (det_float rcp/rsqrt); #616 #598 lit boxes for ocean/precipitation; #442 next (auto probe spacing from free height, approved); #613 #604 lockstep for texture/decal/flipbook decodes and CPU terrain jobs; #615 #608 depth-format images get dedicated memory (the 24 L4 volume failures come from the volumetrics harness's sampled depth image); #617 #606 shard balancing by measured scene time (~34/34/34 min vs 25/24/53); #611 async rts.map bake + editor button (plan approved). New issues: #608, #609, #611 (#610 closed as duplicate). Modal this month ≈ $1.9 of $30.
- 2026-12-05 02:40: **Night.** Merged #569, #587, #597, #601, #618, #615 (#608: depth-format images get dedicated memory; 38/38 L4 volume tests pass), #616 (#598 lit boxes for ocean/precipitation), #613 (#604 lockstep consumers), #621 (#620: the intermittent Windows `GpuDecals.TheRecordCacheFollowsAPlayStopRestore` SEH was a test double-emplace of `Transform`, entt UB with asserts compiled out; it ejected about seven merge-queue groups), #614 (R14.4.1 biome recipes + CPU reference). **Queued:** #631 (#629 `ENGINE_ENTT_ASSERTS=ON` in every CI test build), #617 (#606 shard balancing: 30/30/36 min, was 25/24/53; dynamic queue follow-up #628). **In flight:** #622 (#442 auto probe spacing; review should-fix: probe/ray budget, freeze only after a valid measurement, acceptance test on real defaults, deferred volume retirement instead of `vkDeviceWaitIdle`; 0.2 m double corner is a known limit held at 1.8, follow-up #625 for v0.5.0); #624 (R14.4.2 GPU biome placement, review fixes done, rebased on master, CI running; PR 3 drawing waits for it); #626 (#611 async rts.map bake + editor buttons, review fixes done, merging master after #613; #627 closed as an orchestrator-caused duplicate); #630 (validate SPIR-V at cook and load) next for the GI worker. **Waiting on the owner:** bless #612 (R24.3 emissive decals, courtyard sheet sent) and #553 (PBR Neutral default: every scene ~30 levels darker, cross-scene sheet sent; the owner said "images look great" without naming the PR, so nothing is blessed yet); v0.5.0 start (E1 undo/redo first). Branches for the owner to delete: `scratch/554-bisect-good`, `scratch/554-base-good`, `scratch/554-bisect-382`, `scratch/554-base-382`, `feat/611-rts-bake-async`, the two #623 diag branches, plus the earlier list. Modal this month ≈ $1.9 of $30.
- 2026-12-05 05:30: **Early morning.** Merged #631 (#629 entt asserts in CI), #617 (#606 shard balancing), #633 (docs), #622 (R15.2.5 #442 auto GI probe spacing: 6400-probe/cascade cap, 0.4 m back-wall corner bounded at 1.4, 3-cascade over-read noted on #625), #632 (#630 SPIR-V validated at cook by the loader's own validator and at load; #630 reopened for the content-hash cache bullet), #624 (R14.4.2 GPU biome placement), #626 (#611 async rts.map bake), #635 (#634 Windows quat-mcp `engine_down_then_up` AddrInUse flake). #624 was ejected once by a cold-sccache timeout after #631's force-include changed every compile key (re-queued, merged). **In flight:** #636 (R26.2 #192 terrain set calibration, look change, CI failing on first push); R14.4 PR 3 design approved (arena + per-draw instance source, 512K default configurable budget) and split into 3a (source/arena/cull/gbuffer/shadow/LOD) and 3b (wind/pick/screenshot row). **Idle workers:** GI (reserved for E1), #617's and #626's. **Waiting on the owner:** #612 and #553 blesses (by PR number), v0.5.0 go (E1 undo/redo first), RTX 3070 timings for R15.2.4. Modal this month ≈ $1.9 of $30.
- 2026-12-05 14:35: **Day.** Merged #637 (docs), #641 (R14.4.3a: device-local biome instance arena written by a biome_expand pass, per-draw instance source through cull/GBuffer/shadow/pick, configurable `biome.arena_instances` default 512K clamped to the device's buffer limits, allocation-failure retry), #642 (R14.4.3b: range wind over arena runs with a per-frame budget and `wind_dropped`, `render.pick` reports biome placements, new `biome-forest` row with no look target yet). **R14.4 is complete.** Follow-ups #638 (GI voxelisation of biome instances), #639 (transparent recipe parts), #640 (decode pool records in consumers). **v0.4.0 code is done; what remains is the owner's:** blesses #636 (R26.2 terrain calibration, sheets sent), #642 (seed the biome-forest look target), #612, #553; RTX 3070 timings if R15.2.4 is to ship. **v0.5.0** (E1 undo/redo first) waits for the owner's go; workers idle. Modal this month ≈ $1.9 of $30.
