# Estado do diagnóstico de entropia PS4

## Resultado do pacote

**NÃO VERIFICADO (depende do CI).** Este ambiente Termux não tem OpenOrbis nem executou o job `pkg`; portanto não há evidência aqui de que `create-gp4` ou `PkgTool.Core pkg_build` tenha produzido um `.pkg`. O workflow agora exporta `OO_PS4_TOOLCHAIN=$OPENORBIS` nos passos que invocam o toolchain, usa `set -euo pipefail` e exige um `.pkg` não vazio antes de imprimir `ls -l`. O artifact `ps4-entropy-pkg` é publicado com `if: always()` para preservar os arquivos que existirem mesmo quando o job falhar.

O alvo de diagnóstico liga `-lSceRandom`, mas **NÃO VERIFICADO (depende do CI)** se isso resolveu `sceRandomGetRandomNumber`. Verificar o log `entropy.log`, o ELF `build/ps4-check/ps4-entropy-check` e a saída `llvm-nm -D --undefined-only`; o workflow registra os símbolos exportados por `libSceRandom.so` e `libSceSysmodule.so`. `sceSysmoduleLoadModule(0x00BA)` segue pendente até o CI confirmar que `libSceSysmodule.so` exporta `sceSysmoduleLoadModule`.

## Diagnóstico executável

`tests/ps4/entropy_main.c` tenta `getrandom`, `sceRandomGetRandomNumber` e `/dev/urandom` separadamente; registra retorno, `errno` e bytes hexadecimais e continua após uma falha de fonte. Em execução no console, tenta gravar os mesmos registros em `/data/opennow-entropy.txt`. O resultado de cada API e a gravação no console são **NÃO VERIFICADO (depende do CI e de hardware)**. A assinatura de `sceRandomGetRandomNumber` também permanece sem validação.

## Limites

Nenhum resultado de compilação/empacotamento confirma execução no console. Não há afirmação de que o `.pkg` instala, abre ou funciona em hardware. O teste do fluxo completo exige o artifact do CI e um PS4 compatível.
