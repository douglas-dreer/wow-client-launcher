# Fluxo de branches

```
main -> develop -> feat/*   (feature nasce de develop)
feat/* -> develop           (PR de feature para develop)
develop -> main             (PR de release; main so aceita de develop)
```

- `main`: sempre estavel, protegida. Aceita PR **somente** de `develop`
  (validado pelo workflow `Main Guard` + branch protection).
- `develop`: integracao das features.
- `feat/*` (ou `fix/*`, `test/*`, `ci/*`): trabalho isolado, sempre criado a partir de `develop`.

## Versionamento

SemVer via tags `vMAJOR.MINOR.PATCH` (ex.: `v0.1.0`). Ao criar o tag, o workflow
`Release` compila nas 3 plataformas, roda os testes e publica a release no GitHub.
