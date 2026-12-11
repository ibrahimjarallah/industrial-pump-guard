# Create the local repository and connect GitHub (Fedora)

These steps assume the starter folder has been extracted to:

`~/workspaces/embedded_dev/industrial-pump-guard`

## 1. Install/check tools

```bash
sudo dnf install git cmake gcc make
# Optional, for creating the GitHub remote from the terminal:
sudo dnf install gh
```

## 2. Validate locally before the first commit

```bash
cd ~/workspaces/embedded_dev/industrial-pump-guard
./scripts/local-ci.sh
```

## 3. Initialize Git and create the first commit

Only run `git init` if this folder is not already a Git repository.

```bash
git init --initial-branch=main
git add -A
git diff --cached --check
git status --short
git commit -m "chore: initialize industrial pump guard project"
```

Review `git status` and `git log -1 --oneline` afterwards.

## 4. Create the GitHub remote

Authenticate first:

```bash
gh auth login
```

After reviewing the contents and deciding that the repository contains no secrets or private data, create a public portfolio repository and push:

```bash
gh repo create industrial-pump-guard --public --source=. --remote=origin --push
```

If you prefer a private repository initially, replace `--public` with `--private`.

## 5. Verify CI

Open the repository on GitHub, select **Actions**, and inspect the `CI` workflow. It should run GCC and Clang builds and unit tests on pushes to `main` and pull requests targeting `main`.

## 6. Normal daily workflow

```bash
git switch -c feat/short-change-name
# edit source/docs and add tests
./scripts/local-ci.sh
git diff --check
git status --short
git add <specific-files>
git commit -m "feat: describe the tested change"
git push -u origin HEAD
```

Open a pull request on GitHub and merge only after CI passes and the diff is reviewed.

## Important scope note

The current CI checks portable host C only. STM32 cross-build, board flashing, hardware tests, Yocto builds and deployment are not yet part of CI. Add those jobs only when their toolchains, runners and test boundaries are defined.
