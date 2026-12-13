<p align="center"><img src="docs/tvos/icon.png" width="140" alt="Ícone"></p>

# Stremio para Apple TV (tvOS)

[![Licença: GPL-3.0](https://img.shields.io/badge/licen%C3%A7a-GPL--3.0-blue.svg)](LICENSE)
[![Plataforma: tvOS 15+](https://img.shields.io/badge/tvOS-15%2B-7B5BF5)](#requisitos)
[![Download](https://img.shields.io/github/v/release/danillovsky/stremio-tvos?label=download&color=7B5BF5)](../../releases/latest)

Um app nativo de Stremio para o Apple TV, com a interface redesenhada no estilo do próprio tvOS e do Apple TV+.

> **Projeto de estudo, sem fins comerciais e não oficial.** Este app foi feito como estudo, a partir de um desafio. Ele é baseado no [Origin](https://github.com/betterstremio/origin), um cliente de código aberto (GPL-3.0) para contas e addons do Stremio. Não é distribuído pela Stremio, e o nome é usado só para identificar com o que ele funciona. Nada é vendido: o código está aqui, inteiro, e o IPA é gratuito.

![Início, com o destaque grande e as fileiras](docs/tvos/home.jpg)

Você entra com a sua conta do Stremio e usa os seus addons. O app não hospeda nem indexa nenhum conteúdo: ele só toca os links que os seus addons devolvem.

## Download

<p align="center">
  <a href="https://github.com/danillovsky/stremio-tvos/releases/latest/download/Stremio-tvOS.ipa">
    <img src="https://img.shields.io/badge/%E2%AC%87%EF%B8%8F%20Baixar%20o%20IPA-vers%C3%A3o%20mais%20nova-7B5BF5?style=for-the-badge&logo=apple&logoColor=white" alt="Baixar o IPA (versão mais nova)" height="44">
  </a>
</p>

Clique no botão e o arquivo `.ipa` baixa direto. Depois, siga a [instalação](#instalação).

### Versões

| Versão | Data | Novidades | Download |
|---|---|---|---|
| 3.2.1 (2) | 13/12/2026 | Destaque do Início com foco geral antes dos botões, trackpad mais preciso e luz suave no card que acompanha o dedo | [Baixar IPA (19,8 MB)](https://github.com/danillovsky/stremio-tvos/releases/download/v3.2.1-tvos.2/Stremio-tvOS.ipa) |
| 3.2.1 | 13/12/2026 | Primeira versão: interface no estilo tvOS e Apple TV+, trackpad corrigido, legendas automáticas, Apple TV acordado no filme e mais leve no Apple TV HD | [Baixar IPA (19,8 MB)](https://github.com/danillovsky/stremio-tvos/releases/download/v3.2.1-tvos/Stremio-tvOS.ipa) |

Notas completas de cada versão na página de [Releases](https://github.com/danillovsky/stremio-tvos/releases).

## Sumário
- [Download](#download)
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
  - Séries e Filmes têm o seu próprio destaque.
- **Card em foco:** abre largo com o trailer e o logo por cima, e a nota, o ano e a sinopse embaixo da fileira.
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
  - deslizar sem clicar anda pelos itens;
  - dá para mudar de direção sem tirar o dedo.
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

Baixe o arquivo `.ipa` pelo [botão de download](#download) ou pela [tabela de versões](#versões).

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
