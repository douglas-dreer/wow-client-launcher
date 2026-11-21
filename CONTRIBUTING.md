# Contribuindo

1. Crie sua branch a partir de `develop`: `git checkout develop && git checkout -b feat/minha-feature`
2. Commits seguindo Conventional Commits (`feat:`, `fix:`, `test:`, `ci:`, `docs:`...).
3. Abra PR para `develop` (a CI precisa passar).
4. Releases: PR `develop` -> `main`, depois tag `vX.Y.Z`.

Veja [docs/BRANCHING.md](docs/BRANCHING.md).
