# Estado do port PS4 e da entropia

## Evidência de CI

No commit `3bb0f592e56a0eb70835ad90b2fc5b8262ad2b31` (`proposta-entropia`), o workflow `ps4-check` compila os 60 arquivos-alvo; o link com `ld.lld` verifica ausência de símbolos indefinidos; `llvm-readelf` exige ELF `DYN`/`EXEC` e entry point diferente de zero; os `NEEDED` incluem as bibliotecas PS4 selecionadas pelo linker. Reproduzir: `gh workflow run ps4-check.yml --ref proposta-entropia`; acompanhar com `gh run watch RUN_ID`; consultar artifacts `check-log` e `ps4-elf`. Alternativa local no ambiente OpenOrbis: `make -k -f Makefile.ps4-check OPENORBIS="$OPENORBIS" LIBCXX_INCLUDE="$LIBCXX_INCLUDE" link`; inspecionar com `llvm-readelf -h -d build/ps4-check/ps4-link-check` e `llvm-nm -D --undefined-only build/ps4-check/ps4-link-check`. Isso comprova compilação/link do alvo de verificação, não um aplicativo PS4 funcional.

## Limites da prova

Não há prova de execução em hardware. As assinaturas de `sceRandomGetRandomNumber` e `sceNetGetRandom` permanecem desconhecidas: headers OpenOrbis têm declarações placeholder, sem samples/docs de uso encontrados no inventário de CI. O `getrandom` do OpenOrbis é um stub `ENOSYS` conforme disassembly do SDK; portanto `ps4_entropy_fill` aborta sempre no estado atual (falha fechada, sem fallback). Não foram provados decodificação de vídeo, UI, áudio nem entrada no PS4.

## Teste de entropia em PS4

`entropy_main` testa duas chamadas a `getrandom`, `sceRandomGetRandomNumber` e `/dev/urandom`, imprime os resultados e grava em `/data/opennow-entropy.txt`. As assinaturas da chamada SCE são tentativas diagnósticas, não uma API validada. Para quem tiver PS4: executar `gh workflow run ps4-check.yml --ref proposta-entropia -f` (ou abrir Actions → `ps4-check` → Run workflow, que equivale a `workflow_dispatch`); baixar o artifact `ps4-entropy-pkg`, instalar/executar o pacote no console e enviar o arquivo `/data/opennow-entropy.txt` junto com o modelo/firmware do console. O pacote ainda não foi testado em hardware.

## Inventário e marcos

- **M1 — compilação:** alvos PS4 para as fontes do app, libpeer, WebRTC, usrsctp, libsrtp, mbedTLS e Jansson; total reportado pelo CI: 60 arquivos.
- **M2 — link:** `crt1.o`, `linker.x`, `ld.lld` e bibliotecas OpenOrbis; verificação de símbolos indefinidos.
- **M3 — ELF:** inspeção de cabeçalho/program headers, entry point e dependências dinâmicas; artifact `ps4-elf`.
- **M4 — diagnóstico:** inventário RNG do SDK, ELF de diagnóstico e job manual para gerar pacote de entropia.
- **M5 — hardware:** pendente; executar pacote, recolher log e validar RNG, decodificação, UI, áudio e entrada. Esses itens não são resultados já obtidos.

## Achados do código Switch e testes host

No código anterior à correção, `ctr_drbg` podia ser usado sem seed de entropia; `utils_random_string` fazia `srand(time(NULL))` e `rand()`. Os testes host registrados em `entropy-test.yml` comparam duas execuções do DRBG não semeado e executam `tests/host/random_string.c`; esses são diagnósticos host, não validação no console. O branch `fix-entropia-geral` contém a correção proposta para semear mbedTLS com RNG do Switch e usar RNG seguro nas strings, mas ainda não foi validado no Switch.
