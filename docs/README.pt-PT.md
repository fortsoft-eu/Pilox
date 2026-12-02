# Pilox

[Čeština](README.cs-CZ.md) · [English (US)](../README.md) · [English (UK)](README.en-GB.md) · [English
(Australia)](README.en-AU.md) · [Deutsch](README.de-DE.md) · [Français](README.fr-FR.md) ·
[Español](README.es-ES.md) · [Italiano](README.it-IT.md) · **Português** · [Polski](README.pl-PL.md) ·
[Slovenčina](README.sk-SK.md) · [Dansk](README.da-DK.md) · [Suomi](README.fi-FI.md) ·
[Íslenska](README.is-IS.md) · [Norsk (bokmål)](README.nb-NO.md) · [Svenska](README.sv-SE.md) ·
[Türkçe](README.tr-TR.md) · [Eesti](README.et-EE.md) · [Gaeilge](README.ga-IE.md) ·
[Lietuvių](README.lt-LT.md) · [Latviešu](README.lv-LV.md) · [Magyar](README.hu-HU.md) ·
[Malti](README.mt-MT.md) · [Nederlands](README.nl-NL.md) · [Română](README.ro-RO.md) ·
[Ελληνικά](README.el-GR.md) · [Bosanski](README.bs-Latn-BA.md) · [Hrvatski](README.hr-HR.md) ·
[Slovenščina](README.sl-SI.md) · [Crnogorski](README.cnr-Latn-ME.md) · [Беларуская](README.be-BY.md) ·
[Български](README.bg-BG.md) · [Македонски](README.mk-MK.md) · [Српски](README.sr-Cyrl-RS.md) ·
[Українська](README.uk-UA.md) · [Русский](README.ru-RU.md)

Personalização nativa do Windows.

## Utilização

Execute Pilox.exe. O Pilox funciona na área de notificação. Clique com o botão direito no ícone para abrir o
menu.

Definições · Ajuda · Acerca de · Sair

Opções ativadas por predefinição no Windows 11: Alt+Tab ao estilo do Windows 10; Cantos das janelas quadrados;
Barra de tarefas compacta; Menu Iniciar compacto; Menus de contexto imersivos do Windows 10; Ocultar ficheiros
e pastas cujo nome começa por um ponto. Aspeto das janelas: Sistema.

## Definições

- **Janelas:** Alt+Tab ao estilo do Windows 10; Cantos das janelas quadrados; Aspeto das janelas.
- **Barra de tarefas:** Barra de tarefas compacta; Usar o controlo de volume retro; Animar a seta dos ícones
  ocultos.
- **Menu Iniciar:** Menu Iniciar compacto; Desativar o deslocamento suave; Mostrar sempre as barras de
  deslocamento; Oferecer sempre abrir a localização do ficheiro; Ícone Definições.
- **Explorador:** Menus de contexto imersivos do Windows 10; Ocultar ficheiros e pastas cujo nome começa por
  um ponto; Ocultar título e ícone do Explorador.
- **Geral:** Idioma da aplicação; Guardar as definições em XML; Iniciar com o Windows; Avisar sobre alterações
  não guardadas; Importar XML…; Exportar XML…

**Guardar:** Guarda as opções e fecha a janela antes da ativação.

**Cancelar:** Descarta as alterações que ainda não foram aplicadas.

**Aplicar:** Guarda as opções e mantém a janela aberta.

As falhas de ativação não apagam as opções guardadas.

O separador selecionado e o estado das janelas são guardados no armazenamento escolhido. A roda sobre os
cabeçalhos dos separadores que não cabem desloca-os sem mudar o separador selecionado.

## Janelas

### Alt+Tab ao estilo do Windows 10

Alternador Alt+Tab independente com pré-visualizações de janelas. A primeira ativação importa as definições do
alternador do ExplorerPatcher. Desativar restaura o alternador anterior.

### Cantos das janelas quadrados

O Pilox utiliza a API pública DWM e um hook de eventos das janelas. Se uma aplicação repuser a sua
preferência, esta é corrigida na verificação seguinte, feita a cada segundo. As alterações existem apenas na
memória; os ficheiros do Windows não são modificados. Desativar repõe as preferências anteriores. Após um
encerramento forçado, volte a abrir as aplicações afetadas.

### Aspeto das janelas

1. Sistema
2. Barras de título sem tema
3. Títulos Windows Basic
4. Títulos Windows Standard
5. Títulos Windows Classic

«Sistema» repõe a moldura do sistema. «Títulos Windows Basic», «Títulos Windows Standard» e «Títulos Windows
Classic» alteram apenas as barras de título e as molduras, sem modificar os controlos internos.

### Títulos Windows Basic

O Windows Basic exclui consolas (PowerShell e Linha de Comandos), Windows Terminal, janelas UWP/WinUI e
janelas sem título padrão. As janelas de pastas do Explorador continuam excluídas. Os cantos retos continuam a
aplicar-se a estas janelas.

Esta opção desativa o desenho das molduras pelo DWM e força a moldura básica do sistema. Os estilos dos
controlos e o conteúdo desenhado pelas aplicações não mudam. Desativar a opção ou sair do Pilox repõe o estado
de desenho anterior.

### Barras de título sem tema

Altera apenas as barras de título e as molduras das janelas. Os controlos internos permanecem inalterados.

## Barra de tarefas

Barra do Windows 11 com botões de 30 DIP e ícones de 16 DIP. Na primeira ativação transfere os símbolos
correspondentes da Microsoft. Desativar ou sair repõe a disposição original. Requer Windows 11 x64.

**Usar o controlo de volume retro** (Barra de tarefas compacta): `[x] Windows 7`; `[ ] Windows 10`.

A janela de progresso só aparece durante a transferência de ficheiros necessários após um início manual. Fica
oculta quando o Programador de Tarefas inicia o Pilox com /startup ou -startup. A reutilização de ficheiros
guardados não apresenta a janela.

A janela apresenta o progresso total da transferência e uma estimativa do tempo restante. A barra completa
permanece visível por instantes quando a preparação termina.

### Animar a seta dos ícones ocultos

Desativar mantém imóvel a seta dos ícones ocultos.

## Menu Iniciar

Mostra o menu Iniciar original do Windows 10 independentemente da barra de tarefas. Desativar ou sair restaura
o modo anterior. Requer Windows 11 x64.

No menu Iniciar compacto, «Desativar o deslocamento suave» desativa o deslocamento suave com a roda do rato;
deixe a caixa desmarcada para manter o deslocamento original.

### Mostrar sempre as barras de deslocamento

Ativado por predefinição. No Iniciar compacto, as barras necessárias permanecem visíveis sem passar o
ponteiro. Desative para seguir a definição do Windows. Aplicar esta alteração recarrega o Iniciar.

### Oferecer sempre abrir a localização do ficheiro

Adiciona ao menu de uma aplicação um comando para abrir a localização do respetivo ficheiro.

### Ícone Definições

Ativado por predefinição. Mostra o botão Definições original na coluna esquerda do Iniciar compacto. Abre as
mesmas Definições do Windows que Win+I.

## Explorador

Menus de contexto imersivos do Windows 10 e a ocultação do título e ícone das janelas de pastas são opções
independentes nas Definições. Ambas são guardadas; a ocultação está desativada por predefinição. Alterá-las
não muda o modo da barra de tarefas.

### Ocultar ficheiros e pastas cujo nome começa por um ponto

Os nomes que começam por um ponto (como .git) são indicados como ocultos nas listagens. Os atributos no disco
não mudam. A escolha é guardada e começa ativada. Atualize a pasta após mudar a opção; mostrar ficheiros
ocultos continua a revelar estes elementos.

Aplica-se a aplicações gráficas que aceitam o hook, incluindo o Explorador. Consolas e processos protegidos
podem ficar excluídos.

## Geral

### Idioma da aplicação

O Pilox oferece 36 variantes de idioma. Escolha o idioma nas definições; a seleção será guardada.
Inicialmente é usado o idioma da interface do Windows ou, se não for suportado, o inglês dos Estados
Unidos. A ajuda integrada funciona sem ligação à Internet.

### Guardar as definições em XML

Quando esta opção está ativa, as definições e as posições das janelas são guardadas em
%AppData%\FortSoft\Pilox\settings.xml. Caso contrário, são guardadas no registo do Windows.

Após guardar o XML, a chave HKCU\SOFTWARE\FortSoft\Pilox é removida; guardar no registo remove o XML
automático.

A gravação e a exportação usam UTF-8 com BOM. A importação aceita XML com ou sem BOM.

A exportação guarda uma cópia das definições num ficheiro XML escolhido. A importação carrega e guarda as
definições de um ficheiro XML.

### Iniciar com o Windows

Inicia o Pilox automaticamente ao iniciar sessão no Windows.

### Avisar sobre alterações não guardadas

Ao fechar as definições com alterações por guardar, é perguntado se pretende guardá-las. Este aviso está
ativado por predefinição e pode ser desativado no separador Geral.

## Ajuda

F1 — Ajuda.

Na Ajuda e em Acerca de, Ctrl+F abre a pesquisa, F3 e Shift+F3 procuram a correspondência seguinte e anterior,
e Ctrl+P abre a impressão. O Windows 11 utiliza o novo diálogo de impressão do sistema. Fechar estes
formulários mantém o Pilox em execução.

A pesquisa memoriza até 30 expressões e as respetivas opções durante a sessão atual.

## Compatibilidade

O Pilox destina-se ao Windows 8, Windows Server 2012 e versões posteriores. Algumas funções exigem o Windows
11 x64. As opções não aplicáveis ao sistema estão esbatidas e indisponíveis.

Windows 8 / 8.1 / 10; Windows Server 2012 / 2012 R2 — opções indisponíveis: Cantos das janelas quadrados;
Barra de tarefas; Menu Iniciar; Alt+Tab ao estilo do Windows 10; Menus de contexto imersivos do Windows 10.
Opções disponíveis: Ocultar ficheiros e pastas cujo nome começa por um ponto; Sistema; Barras de título sem
tema; Títulos Windows Basic; Títulos Windows Standard; Títulos Windows Classic; Ocultar título e ícone do
Explorador.

## Linha de comandos

```text
Pilox.exe /startup
Pilox.exe -startup
```

## Compilação

Abra Pilox.slnx no Visual Studio com as ferramentas MSVC v145 x86/x64 e Windows SDK 10.0.26100.0 ou utilize os
comandos abaixo. O runtime ligado estaticamente dispensa uma instalação separada. Saída: Release\Pilox.exe.

```powershell
msbuild Pilox.slnx /p:Configuration=Release /p:Platform=x86
msbuild Pilox.slnx /p:Configuration=Debug /p:Platform=x86
```

## Licença

[license.txt](../license.txt)
