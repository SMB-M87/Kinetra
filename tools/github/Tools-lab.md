# Keeping Kinetra-Lab in step with the engine

The games live in Kinetra-Lab, which uses one fixed version of Kinetra. After every change to the engine, somebody would have to tell Lab to use the newer version. And somebody would have to find out whether that breaks a game. Two scripts do this work.

## Table of contents

- [Moving the pointer](#moving-the-pointer)
- [When it waits](#when-it-waits)
- [When it fails](#when-it-fails)
- [Which Lab to build against](#which-lab-to-build-against)

[Tools](Tools) · [Documentation index](Home)

## Moving the pointer

Lab holds Kinetra as a *submodule*: the folder `external/Kinetra` records one commit, the *pointer*. [lab_pointer.sh](https://github.com/SMB-M87/Kinetra/blob/main/tools/lab_pointer.sh) moves that pointer to Kinetra's newest `main`. The workflow [lab-pointer](Work-automation#lab-pointer-lab-follows-kinetra) runs it after every merge into Kinetra, every hour in case a run was missed, and by hand.

It opens a pull request in Lab, from the branch `chore/kinetra-pointer`, or updates the one that is open, and turns on auto-merge. GitHub then merges it as soon as Lab's own tests pass. The same commit repairs Lab's links to wiki pages that have moved ([relinking](Tools-wiki#finished-pages-move-out-of-the-repository)), because otherwise the pointer move would break Lab's documentation check.

```sh
bash tools/lab_pointer.sh --dry-run   # says what it would do, writes nothing
```

It needs bash, git, `gh`, `jq` and Python 3.

## When it waits

It does nothing when Lab already has the newest Kinetra. It also waits in two situations, and a later run catches up:

- **Another open Lab pull request moves the pointer.** That one belongs to a change in both repositories and records the Kinetra commit it needs. The pointer must not overtake it.
- **Lab's own wiki-history pull request is open.** It rewrites the same links.

The pointer only moves forward. If Lab records a commit that is not part of Kinetra's `main`, for example one that was squashed away, the script stops: a person has to look at that.

## When it fails

A pointer pull request whose tests fail stays open. That is not a fault of the script but its use: this is where a change shows up that makes a game behave differently in a way only Lab's long tests see. It is repaired like any other pointer move.

Every refusal by GitHub ends the run with an error, so it is red in Actions and never passes as "nothing to do".

The script needs two tokens, because the workflow's own token cannot write in another repository. And a pull request opened with that token would not start Lab's tests. `LAB_TOKEN` writes in Lab. The workflow fills it from the secret `LAB_POINTER_TOKEN`, a token for Kinetra-Lab only, with *Contents* and *Pull requests* on read and write. `KINETRA_TOKEN` reads Kinetra. Without them the script uses the login of `gh`.

## Which Lab to build against

A change that breaks Lab's build or its quick tests should be caught earlier, before it merges into Kinetra. CI's `lab` job therefore builds and tests Lab against every Kinetra pull request ([the Lab check](Work-workflow-lab#the-lab-check)). But against which Lab? If you rename a function in the engine, Lab's `main` still uses the old name. The fix is in your own Lab pull request.

[lab_ref.py](https://github.com/SMB-M87/Kinetra/blob/main/tools/lab_ref.py) picks it: the newest open Lab pull request that links your Kinetra pull request *and* changes `external/Kinetra`. If there is none, it takes Lab's `main`.

- **How it recognises the link:** `SMB-M87/Kinetra#<n>`, `Kinetra#<n>` or the full address. A bare `#<n>` in Lab means Lab's own number and does not count.
- **Never from a fork.** The run on `main` saves the compiler's cache, which every later pull request reads. Code that anyone could have proposed must not run there, or it could poison that cache.
- **After the merge** it looks up which pull request the commit came from, so `main` builds the same pair again.
- **The automatic pointer pull request is skipped.** It lists the Kinetra changes it brings, but fixes none of them.

```sh
python3 tools/lab_ref.py --pr <n>          # which Lab commit does CI build for this one?
```

It prints the commit, the Lab pull request and the Kinetra pull request, for the job to use. When GitHub cannot be read, it falls back to Lab's `main` with a warning, since that is right for most changes.
