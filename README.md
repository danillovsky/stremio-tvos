<p align="center"><img src="docs/tvos/icon.png" width="140" alt="Icon"></p>

**English** · [Português](#stremio-para-apple-tv-tvos)

# Stremio for Apple TV (tvOS)

[![License: GPL-3.0](https://img.shields.io/badge/license-GPL--3.0-blue.svg)](LICENSE)
[![Plataforma: tvOS 15+](https://img.shields.io/badge/tvOS-15%2B-7B5BF5)](#requirements)
[![Download](https://img.shields.io/github/v/release/danillovsky/stremio-tvos?label=download&color=7B5BF5)](../../releases/latest)

A native Stremio app for Apple TV, with its interface redesigned in the style of tvOS itself and Apple TV+.

> **A study project: non-commercial and unofficial.** This app was made as a study, from a challenge. It is based on [Origin](https://github.com/betterstremio/origin), an open-source (GPL-3.0) client for Stremio accounts and addons. It is not distributed by Stremio, and the name is used only to say what it works with. Nothing is sold: the full source is here, and the IPA is free.

![Home, with the large billboard and the rows](docs/tvos/home.jpg)

You sign in with your Stremio account and use your own addons. The app does not host or index any content: it only plays the links your addons return.

## Download

<p align="center">
  <a href="https://github.com/danillovsky/stremio-tvos/releases/latest/download/Stremio-tvOS.ipa">
    <img src="https://img.shields.io/badge/%E2%AC%87%EF%B8%8F%20Download%20the%20IPA-latest%20version-7B5BF5?style=for-the-badge&logo=apple&logoColor=white" alt="Download the IPA (latest version)" height="44">
  </a>
</p>

Click the button and the `.ipa` file downloads directly. Then follow the [installation](#installation) steps.

### Versions

| Version | Date | What's new | Download |
|---|---|---|---|
| 1.1 | Dec 14, 2026 | tvOS native focus (the system's own navigation and focus sound), Siri Remote timeline scrubbing, clearer focus in Continue Watching, more controlled scrolling, faster title browsing, instant Keys panels and QR codes, quicker tab switches, and an in-app link to new releases | [Download IPA (19.8 MB)](https://github.com/danillovsky/stremio-tvos/releases/download/v1.1/Stremio-tvOS.ipa) |
| 1.0 | Dec 13, 2026 | First version: tvOS and Apple TV+ style interface, billboard with trailer on Home, Apple TV+ style title page, smooth transitions between titles, clean player, automatic subtitles, more precise Siri Remote, Apple TV stays awake during films, lighter on Apple TV HD | [Download IPA (19.8 MB)](https://github.com/danillovsky/stremio-tvos/releases/download/v1.0/Stremio-tvOS.ipa) |

Full notes for each version are on the [Releases](https://github.com/danillovsky/stremio-tvos/releases) page.

## Contents
- [Download](#download)
- [What's different](#whats-different)
- [Requirements](#requirements)
- [Installation](#installation)
  - [Apps that sign the IPA](#apps-that-sign-the-ipa)
  - [Add as a source](#add-as-a-source)
  - [Verify the download](#verify-the-download)
- [Limitations](#limitations)
- [Build it yourself](#build-it-yourself)
- [Contributing](#contributing)
- [Credits and license](#credits-and-license)

## What's different

Every Origin feature is still there. What changed is the interface and how it behaves on Apple TV.

### Interface
- **Home in the style of Netflix and Apple TV+:**
  - a large billboard at the top, with trailer, logo, type (Movie or Series), year, runtime, description and dots to move between titles;
  - when you come down from the menu, the whole billboard is selected first: left and right move between titles, and down reaches Play and More info;
  - Series and Movies each have their own billboard.
- **Focused card:** opens wide with the trailer and the logo on top, and the rating, year and synopsis under the row.
- **Smooth transitions between titles:** the row glides, and the old title cross-fades into the new one instead of jumping.
- **Bigger posters**, easier to read from the couch.
- **Continue Watching** with the title's name and description.
- **Title page in the style of Apple TV+:**
  - the trailer plays full screen in the background;
  - the details sit small in the bottom corner;
  - "Starring…" appears next to the buttons;
  - swipe sideways to go to the next title in the row without going back.
- **Quiet glass buttons**, with the white tvOS focus and no loud colors.
- **Player redesigned in the tvOS style:**
  - small, light buttons;
  - an edge-to-edge progress bar;
  - outlined quality badges (4K, HDR, Dolby, audio, subtitles).
- **Typography:** Plus Jakarta Sans, Stremio's typeface, across the whole app.
- **Screensaver** with just the films going by, no clock.

![Title page](docs/tvos/titulo.jpg)

### Remote and behavior
- **Siri Remote trackpad fixed**, including the 1st-generation black remote:
  - swiping without clicking moves through items, with precise steps;
  - you can change direction without lifting your finger;
  - the focused card has a soft light that follows your finger, as on Apple TV.
- **Apple TV does not fall asleep in the middle of a film**, not even while it loads.
- **Automatic subtitles:**
  - a film dubbed in your language starts without subtitles;
  - a film in another language turns subtitles on by itself in your language, already synced;
  - the subtitles button just turns them on and off, and the full options are on a button next to it.
- **Animations:** spring-based; the focused card grows and tilts a little with your finger, and tabs slide.
- **No tutorials** every time it opens, and no rating notice at the start of a film.

### Performance
- When nothing moves, the app draws 30 frames per second instead of 60. Touch the remote and it is back to 60 at once.
- Image memory is capped on Apple TV HD (2 GB), so the system does not close the app.

![Player](docs/tvos/player.jpg)

## Requirements
- Apple TV HD or Apple TV 4K, with tvOS 15 or later.
- A Mac or PC on the same Wi-Fi network as the Apple TV, to install it.
- A Stremio account with your addons.

## Installation

Download the `.ipa` file with the [download button](#download) or from the [versions table](#versions).

Apps from outside the App Store must be **signed** with an Apple certificate to open on Apple TV. How long an install lasts depends on the certificate:

| Certificate | Cost | Valid for |
|---|---|---|
| Regular Apple ID | free | 7 days (then just reinstall) |
| Paid certificate service | about US$ 10 to 25 | about 1 year |
| Apple Developer account | US$ 99 per year | 1 year |

### Apps that sign the IPA

Apple TV has no browser or installer of its own, so the IPA is signed and sent from a computer.

| App | Runs on | Note |
|---|---|---|
| [Sideloadly](https://sideloadly.io) | Mac and Windows | The simplest. Tested in this project, on an Apple TV HD. |
| [Xcode](https://developer.apple.com/xcode/) | Mac | Apple's official way, through the Devices window. |
| [AltStore Classic](https://altstore.io) + AltServer | Mac and Windows | Accepts this project's [source](#add-as-a-source). Not tested on Apple TV. |

Apps that sign on the iPhone itself (Feather, ESign, Scarlet) install on the iPhone, not on Apple TV.

The most common ways are below, from the easiest to the longest-lasting.

### Option 1: Sideloadly with your Apple ID (free, lasts 7 days)

[Sideloadly](https://sideloadly.io) signs the IPA with your own Apple ID and installs it over the network.

1. **Install Sideloadly** on your Mac or Windows PC.
   - On Windows, also install iTunes and iCloud downloaded from Apple's website, not the Microsoft Store versions.
2. **Pair the Apple TV:**
   - keep the computer and the Apple TV on the same Wi-Fi network;
   - on Apple TV, open **Settings > Remotes and Devices > Remote App and Devices** and leave that screen open;
   - on a Mac, if needed, pair through **Xcode > Window > Devices and Simulators**, with the code shown on the TV.
3. **Install:**
   - open Sideloadly and pick the Apple TV in the device list;
   - drag the `.ipa` file into the window;
   - sign in with your Apple ID and click **Start**.
4. The app appears on the Apple TV home screen as **Stremio**.

With a free Apple ID, the signature lasts **7 days**. After that the app stops opening; just repeat step 3. Your data and sign-in stay. Apple also limits a free account to 3 apps installed this way.

> Tip: if Sideloadly complains about the app identifier, turn on the *bundle ID* change in the advanced options. The app works the same.

### Option 2: Xcode (free, lasts 7 days)
If you already use Xcode, sign in with your Apple ID in **Xcode > Settings > Accounts**. Then install the signed IPA through the **Devices and Simulators** window. It lasts as long as option 1.

### Option 3: Apple Developer account (US$ 99 per year)
With the [Apple Developer Program](https://developer.apple.com/programs/), the signature lasts **1 year**. Use Sideloadly or Xcode the same way, signed in with the developer account. It is the most stable option if you don't want to reinstall every week.

### Option 4: paid certificate services (about 1 year)
Some services register your device on one of their developer accounts and sell a certificate that lasts about 1 year. Prices are around US$ 10 to US$ 25. With the certificate, you sign the IPA in Sideloadly and the app lasts much longer than 7 days.

Before paying, check:
- that the service **signs Apple TV (tvOS) apps**, because many only handle iPhone and iPad;
- the service's reviews, because these are third-party companies and Apple can revoke certificates.

### Add as a source

This repository has an AltStore-format source that lists the latest version with its link, size and SHA-256. Signing apps that accept sources show the app and download the IPA directly from it:

```
https://raw.githubusercontent.com/danillovsky/stremio-tvos/main/stremio-tvos-source.json
```

Paste this address in the **Sources** area of your signing app.

### Verify the download

This is optional: the direct download is enough to install.

<details>
<summary>To check that the IPA arrived intact (optional)</summary>

Each Release includes a `.sha256` file next to the IPA. On a Mac, run this in Terminal, in the download folder:

```bash
shasum -a 256 Stremio-tvOS.ipa
```

The code it prints should match the one in the Release's `.sha256` file.

</details>

## Limitations
- **Unofficial.** Stremio does not support this app. Report problems with it here, not to Stremio or to Origin.
- **Same identifier as Origin** (`io.github.betterstremio.origin`): if you already have the official Origin on your Apple TV, this app replaces it. To keep both, change the *bundle ID* in Sideloadly.
- **Torrents don't play on tvOS.** Use addons that return direct or debrid links.
- **Nuvio, Trakt and TMDB sign-in:** the keys for these services stay with Origin's maintainers and are not in this build. Signing in with a Stremio account works normally.
- **No automatic updates:** the app does not update itself. Download the new IPA from Releases and install it over the old one.

## Build it yourself

You need a Mac with Xcode and the tvOS SDK.

```bash
# 1. Download and build the libraries for tvOS (only once)
bash tools/apple/build-deps.sh tvos

# 2. Build the app and create the IPA in dist/
BUILD_ROOT=$HOME/obuild/origin bash packaging/tvos/pack.sh
```

If the code is in a folder synced with iCloud (such as Documents), keep `BUILD_ROOT` outside it. iCloud breaks the files' signatures.

For the Apple TV simulator:

```bash
TVOS_SLICE=simulator OUT=$HOME/obuild/origin/sim BUILD_ROOT=$HOME/obuild/origin-sim bash packaging/tvos/pack.sh
```

More details in [docs/building.md](docs/building.md). Origin's original README is in [docs/ORIGIN-README.md](docs/ORIGIN-README.md).

## Contributing

Suggestions and fixes are welcome. Open an [issue](../../issues) with:
- your Apple TV model and tvOS version;
- what you did, what you expected and what happened;
- a photo of the screen, if you can.

Pull requests are welcome too, as long as they follow the GPL-3.0 license.

## Credits and license
- **[Origin](https://github.com/betterstremio/origin)**, by betterstremio: the base of this app (C, SDL2, libmpv).
- **[Stremio](https://www.stremio.com)**: the reference look and the addon ecosystem.
- **[Plus Jakarta Sans](https://github.com/tokotype/PlusJakartaSans)**: SIL Open Font License (see `assets/fonts/PLUS-JAKARTA-SANS-LICENSE.txt`).

Stremio is a trademark of SmartCode OOD. This study project is not affiliated with, endorsed or sponsored by Stremio or SmartCode OOD. The name only says what the app works with.

Distributed under the **GNU GPL-3.0**, the same license as Origin (see [LICENSE](LICENSE)). Anyone can study, modify and redistribute it, as long as they keep the same license and publish the source.

---

[English](#stremio-for-apple-tv-tvos) · **Português**

# Stremio para Apple TV (tvOS)

Um app nativo de Stremio para o Apple TV, com a interface redesenhada no estilo do próprio tvOS e do Apple TV+.

> **Projeto de estudo, sem fins comerciais e não oficial.** Este app foi feito como estudo, a partir de um desafio. Ele é baseado no [Origin](https://github.com/betterstremio/origin), um cliente de código aberto (GPL-3.0) para contas e addons do Stremio. Não é distribuído pela Stremio, e o nome é usado só para identificar com o que ele funciona. Nada é vendido: o código está aqui, inteiro, e o IPA é gratuito.

![Início, com o destaque grande e as fileiras](docs/tvos/home.jpg)

Você entra com a sua conta do Stremio e usa os seus addons. O app não hospeda nem indexa nenhum conteúdo: ele só toca os links que os seus addons devolvem.

## Baixar

<p align="center">
  <a href="https://github.com/danillovsky/stremio-tvos/releases/latest/download/Stremio-tvOS.ipa">
    <img src="https://img.shields.io/badge/%E2%AC%87%EF%B8%8F%20Baixar%20o%20IPA-vers%C3%A3o%20mais%20nova-7B5BF5?style=for-the-badge&logo=apple&logoColor=white" alt="Baixar o IPA (versão mais nova)" height="44">
  </a>
</p>

Clique no botão e o arquivo `.ipa` baixa direto. Depois, siga a [instalação](#instalação).

### Versões

| Versão | Data | Novidades | Download |
|---|---|---|---|
| 1.1 | 14/12/2026 | Foco nativo do tvOS (a navegação e o som de foco do próprio sistema), arraste na linha do tempo com o Siri Remote, foco mais visível em Continuar assistindo, rolagem mais controlada, troca de títulos mais rápida, painéis de Chaves e QR que abrem na hora, troca de abas mais ágil e aviso de nova versão dentro do app | [Baixar IPA (19,8 MB)](https://github.com/danillovsky/stremio-tvos/releases/download/v1.1/Stremio-tvOS.ipa) |
| 1.0 | 13/12/2026 | Primeira versão: interface no estilo tvOS e Apple TV+, destaque com trailer no Início, página do título como no Apple TV+, transições suaves entre os títulos, player limpo, legendas automáticas, Siri Remote mais preciso, Apple TV acordado no filme e mais leve no Apple TV HD | [Baixar IPA (19,8 MB)](https://github.com/danillovsky/stremio-tvos/releases/download/v1.0/Stremio-tvOS.ipa) |

Notas completas de cada versão na página de [Releases](https://github.com/danillovsky/stremio-tvos/releases).

## Sumário
- [Download](#baixar)
- [O que tem de diferente](#o-que-tem-de-diferente)
- [Requisitos](#requisitos)
- [Instalação](#instalação)
  - [Apps que assinam o IPA](#apps-que-assinam-o-ipa)
  - [Adicionar como fonte](#adicionar-como-fonte)
  - [Conferir o download](#conferir-o-download)
- [Limitações](#limitações)
- [Compilar você mesmo](#compilar-você-mesmo)
- [Contribuir](#contribuir)
- [Créditos e licença](#créditos-e-licença)

## O que tem de diferente

Todas as funções do Origin continuam. O que mudou foi a interface e o comportamento no Apple TV.

### Interface
- **Início no estilo Netflix e Apple TV+:**
  - um destaque grande no topo, com trailer, logo, tipo (Filme ou Série), ano, duração, descrição e bolinhas para passar entre os títulos;
  - ao descer do menu, o destaque inteiro fica selecionado primeiro: para os lados você passa os títulos, e para baixo chega em Reproduzir e Mais informações;
  - Séries e Filmes têm o seu próprio destaque.
- **Card em foco:** abre largo com o trailer e o logo por cima, e a nota, o ano e a sinopse embaixo da fileira.
- **Transições suaves entre títulos:** a fileira desliza, e o título antigo se mistura ao novo em vez de dar um salto.
- **Pôsteres maiores**, mais fáceis de ler do sofá.
- **Continuar assistindo** com o nome e a descrição do título.
- **Página do filme no estilo Apple TV+:**
  - o trailer passa em tela cheia no fundo;
  - as informações ficam pequenas no canto de baixo;
  - "Estrelando…" aparece ao lado dos botões;
  - dá para deslizar para os lados e passar para o próximo título da fileira sem voltar.
- **Botões discretos de vidro**, com o foco branco do tvOS, sem cores fortes.
- **Player redesenhado no estilo do tvOS:**
  - botões pequenos e claros;
  - barra de tempo de ponta a ponta;
  - selos de qualidade com contorno (4K, HDR, Dolby, áudio, legenda).
- **Tipografia:** Plus Jakarta Sans, a fonte do Stremio, em todo o app.
- **Tela de descanso** só com os filmes passando, sem relógio.

![Página do filme](docs/tvos/titulo.jpg)

### Controle e comportamento
- **Trackpad do Siri Remote corrigido**, inclusive no controle preto de 1ª geração:
  - deslizar sem clicar anda pelos itens, com passos precisos;
  - dá para mudar de direção sem tirar o dedo;
  - o card em foco tem uma luz suave que acompanha o dedo, como no Apple TV.
- **O Apple TV não dorme no meio do filme**, nem enquanto carrega.
- **Legendas automáticas:**
  - filme dublado no seu idioma: começa sem legenda;
  - filme em outro idioma: a legenda liga sozinha no seu idioma, já sincronizada;
  - o botão de legenda só liga e desliga, e as opções completas ficam num botão ao lado.
- **Animações:** com mola, o card em foco cresce e inclina um pouco seguindo o dedo, e as abas deslizam.
- **Sem tutoriais** a cada abertura, e sem o aviso de classificação no começo do filme.

### Desempenho
- Parado, o app desenha 30 quadros por segundo em vez de 60. Ao mexer no controle, volta a 60 na hora.
- A memória de imagens é limitada no Apple TV HD (2 GB), para o sistema não fechar o app.

![Player](docs/tvos/player.jpg)

## Requisitos
- Apple TV HD ou Apple TV 4K, com tvOS 15 ou mais novo.
- Um Mac ou PC na mesma rede Wi-Fi do Apple TV, para instalar.
- Uma conta do Stremio com os seus addons.

## Instalação

Baixe o arquivo `.ipa` pelo [botão de download](#baixar) ou pela [tabela de versões](#versões).

Apps de fora da App Store precisam ser **assinados** com um certificado da Apple para abrir no Apple TV. Quanto tempo a instalação dura depende do certificado:

| Certificado | Custo | Validade |
|---|---|---|
| Apple ID comum | grátis | 7 dias (depois é só reinstalar) |
| Serviço pago de certificado | cerca de US$ 10 a 25 | cerca de 1 ano |
| Conta de desenvolvedor da Apple | US$ 99 por ano | 1 ano |

### Apps que assinam o IPA

O Apple TV não tem navegador nem instalador próprio, então o IPA é assinado e enviado a partir de um computador.

| App | Onde roda | Observação |
|---|---|---|
| [Sideloadly](https://sideloadly.io) | Mac e Windows | O mais simples. Testado neste projeto, num Apple TV HD. |
| [Xcode](https://developer.apple.com/xcode/) | Mac | O caminho oficial da Apple, pela janela Devices. |
| [AltStore Classic](https://altstore.io) + AltServer | Mac e Windows | Aceita a [fonte](#adicionar-como-fonte) deste projeto. Não testado no Apple TV. |

Apps que assinam direto no iPhone (Feather, ESign, Scarlet) instalam no próprio iPhone, não no Apple TV.

As formas mais comuns estão abaixo, da mais fácil à que dura mais.

### Opção 1: Sideloadly com o seu Apple ID (grátis, vale 7 dias)

O [Sideloadly](https://sideloadly.io) assina o IPA com o seu próprio Apple ID e instala pela rede.

1. **Instale o Sideloadly** no Mac ou no Windows.
   - No Windows, instale também o iTunes e o iCloud baixados do site da Apple, não os da Microsoft Store.
2. **Pareie o Apple TV:**
   - deixe o computador e o Apple TV na mesma rede Wi-Fi;
   - no Apple TV, abra **Ajustes > Remotos e Dispositivos > App Remoto e Dispositivos** e deixe essa tela aberta;
   - no Mac, se precisar, pareie pelo **Xcode > Window > Devices and Simulators**, com o código que aparece na TV.
3. **Instale:**
   - abra o Sideloadly e escolha o Apple TV na lista de dispositivos;
   - arraste o arquivo `.ipa` para a janela;
   - entre com o seu Apple ID e clique em **Start**.
4. O app aparece na tela inicial do Apple TV como **Stremio**.

Com Apple ID gratuito, a assinatura vale **7 dias**. Depois disso, o app para de abrir e é só repetir o passo 3. Seus dados e o login continuam. A Apple também limita uma conta gratuita a 3 apps instalados assim.

> Dica: se o Sideloadly reclamar do identificador do app, ative nas opções avançadas a troca do *bundle ID*. O app funciona igual.

### Opção 2: Xcode (grátis, vale 7 dias)
Se você já usa o Xcode, entre com o seu Apple ID em **Xcode > Settings > Accounts**. Depois, instale o IPA assinado pela janela **Devices and Simulators**. A validade é a mesma da opção 1.

### Opção 3: conta de desenvolvedor da Apple (US$ 99 por ano)
Com o [Apple Developer Program](https://developer.apple.com/programs/), a assinatura vale **1 ano**. Você usa o Sideloadly ou o Xcode do mesmo jeito, só que entrando com a conta de desenvolvedor. É a opção mais estável para quem não quer reinstalar toda semana.

### Opção 4: serviços pagos de certificado (cerca de 1 ano)
Alguns serviços registram o seu aparelho numa conta de desenvolvedor deles e vendem um certificado que dura cerca de 1 ano. Os preços giram em torno de US$ 10 a US$ 25. Com o certificado em mãos, você assina o IPA no Sideloadly e o app dura muito mais que 7 dias.

Antes de pagar, confira:
- se o serviço **assina apps de Apple TV (tvOS)**, porque muitos só atendem iPhone e iPad;
- as avaliações do serviço, porque são empresas de terceiros e a Apple pode cancelar certificados.

### Adicionar como fonte

Este repositório tem uma fonte no formato do AltStore, que lista a versão mais nova com link, tamanho e SHA-256. Apps de assinatura que aceitam fontes mostram o app e baixam o IPA direto por ela:

```
https://raw.githubusercontent.com/danillovsky/stremio-tvos/main/stremio-tvos-source.json
```

Cole esse endereço na área **Sources** (ou **Fontes**) do app de assinatura.

### Conferir o download

Não é obrigatório: o download direto já basta para instalar.

<details>
<summary>Para quem quer conferir que o IPA chegou inteiro (opcional)</summary>

Cada Release traz o arquivo `.sha256` junto do IPA. No Mac, rode no Terminal, na pasta do download:

```bash
shasum -a 256 Stremio-tvOS.ipa
```

O código que aparecer deve ser igual ao do arquivo `.sha256` da Release.

</details>

## Limitações
- **Não oficial.** A Stremio não dá suporte a este app. Problemas com ele devem ser relatados aqui, não para a Stremio nem para o Origin.
- **O mesmo identificador do Origin** (`io.github.betterstremio.origin`): se você já tem o Origin oficial instalado no Apple TV, este app o substitui. Para ter os dois, troque o *bundle ID* no Sideloadly.
- **Torrents não tocam no tvOS.** Use addons que devolvem links diretos ou de serviços de debrid.
- **Login do Nuvio, Trakt e TMDB:** as chaves desses serviços ficam com os mantenedores do Origin e não vêm neste build. O login com conta do Stremio funciona normalmente.
- **Atualização automática:** o app não se atualiza sozinho. Baixe o IPA novo em Releases e instale por cima.

## Compilar você mesmo

É preciso um Mac com Xcode e o SDK do tvOS.

```bash
# 1. Baixa e compila as bibliotecas para o tvOS (uma vez só)
bash tools/apple/build-deps.sh tvos

# 2. Compila o app e gera o IPA em dist/
BUILD_ROOT=$HOME/obuild/origin bash packaging/tvos/pack.sh
```

Se o código estiver numa pasta sincronizada com o iCloud (como Documentos), mantenha o `BUILD_ROOT` fora dela. O iCloud quebra a assinatura dos arquivos.

Para o simulador de Apple TV:

```bash
TVOS_SLICE=simulator OUT=$HOME/obuild/origin/sim BUILD_ROOT=$HOME/obuild/origin-sim bash packaging/tvos/pack.sh
```

Mais detalhes em [docs/building.md](docs/building.md). O README original do Origin está em [docs/ORIGIN-README.md](docs/ORIGIN-README.md).

## Contribuir

Sugestões e correções são bem-vindas. Abra uma [issue](../../issues) com:
- o modelo do Apple TV e a versão do tvOS;
- o que você fez, o que esperava e o que aconteceu;
- se possível, uma foto da tela.

Pull requests também são bem-vindos, desde que sigam a licença GPL-3.0.

## Créditos e licença
- **[Origin](https://github.com/betterstremio/origin)**, de betterstremio: a base deste app (C, SDL2, libmpv).
- **[Stremio](https://www.stremio.com)**: o visual de referência e o ecossistema de addons.
- **[Plus Jakarta Sans](https://github.com/tokotype/PlusJakartaSans)**: licença SIL Open Font License (veja `assets/fonts/PLUS-JAKARTA-SANS-LICENSE.txt`).

Stremio é marca da SmartCode OOD. Este projeto de estudo não é afiliado, endossado nem patrocinado pela Stremio ou pela SmartCode OOD. O nome indica só com o que o app funciona.

Distribuído sob a **GNU GPL-3.0**, a mesma licença do Origin (veja [LICENSE](LICENSE)). Qualquer pessoa pode estudar, modificar e redistribuir, desde que mantenha a mesma licença e publique o código.
