# Estado do port PS4 e da entropia

## Evidência de CI

No commit `3bb0f592e56a0eb70835ad90b2fc5b8262ad2b31` (`proposta-entropia`), `check.log` tem 80 caminhos `.o` únicos: 23 usrsctp, 8 GFN, 10 WebRTC, 21 libpeer e 18 libsrtp. O job seguinte linka também mbedTLS/Jansson. O link com `ld.lld` verifica ausência de símbolos indefinidos; `llvm-readelf` exige ELF `DYN`/`EXEC`, entry point diferente de zero e registra `NEEDED` das bibliotecas PS4. Reproduzir: `gh workflow run ps4-check.yml --ref proposta-entropia`; consultar artifacts `check-log` e `ps4-elf`. Alternativa local no ambiente OpenOrbis: `make -k -f Makefile.ps4-check OPENORBIS="$OPENORBIS" LIBCXX_INCLUDE="$LIBCXX_INCLUDE" link`; inspecionar com `llvm-readelf -h -d build/ps4-check/ps4-link-check` e `llvm-nm -D --undefined-only build/ps4-check/ps4-link-check`. Isso comprova o alvo de verificação, não um aplicativo PS4 funcional.

## Limites da prova

Não há prova de execução em hardware. As assinaturas de `sceRandomGetRandomNumber` e `sceNetGetRandom` permanecem desconhecidas: headers OpenOrbis têm declarações placeholder, sem samples/docs de uso encontrados no inventário de CI. O `getrandom` do OpenOrbis é stub `ENOSYS` conforme disassembly do SDK; `ps4_entropy_fill` deve abortar (inferido do stub e do código; não executado). Não foram provados decodificação de vídeo, UI, áudio nem entrada no PS4.

## Teste de entropia em PS4

`entropy_main` testa duas chamadas a `getrandom`, `sceRandomGetRandomNumber` e `/dev/urandom`, imprime os resultados e grava em `/data/opennow-entropy.txt`. As assinaturas da chamada SCE são tentativas diagnósticas, não uma API validada. Para quem tiver PS4: executar `gh workflow run ps4-check.yml --ref proposta-entropia` (ou Actions → `ps4-check` → Run workflow); baixar o artifact `ps4-entropy-pkg`, instalar/executar o pacote no console e enviar `/data/opennow-entropy.txt` junto com modelo/firmware. O pacote ainda não foi testado em hardware.

## Etapas de CI concluídas

Compilação dos objetos listados acima; link com verificação de símbolos indefinidos; inspeção de ELF/entry point/`NEEDED`; inventário de RNG no SDK; diagnóstico ELF e workflow manual para empacotar `entropy_main`. São etapas de CI, não marcos de porte.

## Inventário e marcos

| Grupo | Portabilidade | Função |
|---|---|---|
| GFN | Portável | API de catálogo, autenticação e sessões em HTTP. |
| WebRTC | Portável | Sinalização, peer connection e mídia. |
| libpeer | Portável | Transporte e primitivas de peer. |
| usrsctp | Portável | Transporte SCTP em userspace. |
| mbedTLS | Portável | TLS e criptografia. |
| Jansson | Portável | Parsing/geração JSON. |
| libsrtp | Portável | Proteção SRTP. |
| Borealis/UI | Dependente de Switch | Widgets e interface do app. |
| Deko3D/render | Dependente de Switch | Renderização de vídeo no Switch. |
| audout | Dependente de Switch | Saída de áudio. |
| nvdec | Dependente de Switch | Decodificação de vídeo por hardware. |
| libnx | Dependente de Switch | Serviços e entrada/saída do sistema. |

Marcos de porte, todos **não iniciados**: **M1 janela e vídeo de teste** (OpenOrbis VideoOut); **M2 rede e login** (serviços de rede e integração de autenticação); **M3 decodificação** (VideoOut e Videodec); **M4 entrada** (Pad); **M5 UI** (janela/VideoOut e camada de UI). As assinaturas dos headers OpenOrbis para VideoOut, AudioOut, Pad e Videodec são placeholders: **NÃO VERIFICADO**. AudioOut também será necessário para validar áudio.

## Achados do código Switch e testes host

No código anterior à correção, `ctr_drbg` podia ser usado sem seed de entropia; `utils_random_string` fazia `srand(time(NULL))` e `rand()`. `ctr_drbg` é testado em `.github/workflows/entropy-test.yml`: `seed=-52`, duas execuções `IGUAIS`. `random_string` é testado no job `check` de `.github/workflows/ps4-check.yml`: antes, 1000 pares iguais e 499500 colisões; depois, 0 e 0. São laços fechados em host, não validação no console. `fix-entropia-geral` está em branch local sem upstream configurado; existe também ref de acompanhamento `meu/fix-entropia-geral`. Não foi validada no Switch.
