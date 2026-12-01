"""
Spotify Genre Sorter — CSV Edition
====================================
Lê um arquivo CSV exportado pelo Exportify (liked.csv) e classifica
cada música por gênero via Last.fm (+ MusicBrainz como fallback),
salvando os resultados em arquivos .txt por gênero.

Como usar:
  1. Exporte suas músicas em: https://watsonbox.github.io/exportify/
  2. Salve o arquivo como liked.csv na mesma pasta deste script
  3. Obtenha uma API Key gratuita em: https://www.last.fm/api/account/create
  4. Crie um arquivo .env com: LASTFM_API_KEY=sua_chave_aqui
  5. Execute: python ordmusic.py

Dependências:
    pip install requests pandas python-dotenv
"""

from __future__ import annotations

import os
import time
from collections import defaultdict
from typing import Optional

import pandas as pd
import requests
from dotenv import load_dotenv

# ─────────────────────────────────────────────────────────────────────────────
# Configuração
# ─────────────────────────────────────────────────────────────────────────────

load_dotenv()

LASTFM_API_KEY = os.getenv("LASTFM_API_KEY", "")
LASTFM_URL     = "http://ws.audioscrobbler.com/2.0/"
LASTFM_DELAY   = 0.25   # s — ~4 req/s

MB_BASE        = "https://musicbrainz.org/ws/2"
MB_HEADERS     = {"User-Agent": "SpotifyGenreSorter/2.0 (contato@exemplo.com)"}
MB_DELAY       = 1.1    # s — ~1 req/s

# Caches — evita consultar o mesmo artista mais de uma vez
_lastfm_cache: dict[str, list[str]] = {}
_mb_cache:     dict[str, list[str]] = {}

# Colunas possíveis no CSV do Exportify
ARTIST_COLS = [
    "Artist Name(s)", "Artist Name", "Artist(s)",
    "Artist", "Artista", "Nome(s) do artista",
]
TRACK_COLS = [
    "Track Name", "Track", "Title",
    "Name", "Nome da música", "Nome da faixa",
]

# ─────────────────────────────────────────────────────────────────────────────
# GENRE_MAP  (peso, [keywords], "Gênero Macro")
#
# • Peso maior = mais específico; usado no sistema de pontuação
# • Keywords são buscadas como substrings das tags retornadas pelas APIs
#   → "rock" casa com "alternative rock", "indie rock", "soft rock" etc.
# • Ordem: do mais específico ao mais genérico — Pop sempre por último
# ─────────────────────────────────────────────────────────────────────────────

GENRE_MAP: list[tuple[int, list[str], str]] = [

    # ── BRASIL ────────────────────────────────────────────────────────────────
    (100, [
        "sertanejo universitário", "sertanejo romântico",
        "sertanejo", "sertaneja",
    ], "Sertanejo"),

    (100, [
        "pagode romântico", "samba-rock", "samba reggae",
        "partido alto", "samba canção", "pagode", "samba",
    ], "Samba / Pagode"),

    (90, [
        "piseiro", "tecnobrega", "brega funk", "arrocha",
        "axé", "forró eletrônico", "forró", "forro",
        "frevo", "maracatu", "xote", "baião", "lambada", "brega",
    ], "Música Brasileira"),

    (90, [
        "música popular brasileira", "mpb",
        "tropicália", "tropicalia", "bossa nova",
        "jovem guarda", "música romântica brasileira",
    ], "MPB / Bossa Nova"),

    # ── HIP-HOP / RAP ────────────────────────────────────────────────────────
    (80, [
        "conscious hip hop", "east coast hip hop", "west coast hip hop",
        "southern hip hop", "rap brasileiro", "trap metal",
        "trap latino", "latin trap", "drill", "phonk",
        "mumble rap", "crunk", "grime", "pop rap",
        "hip hop", "hip-hop", "rap", "trap",
    ], "Hip-Hop / Rap"),

    # ── R&B / SOUL ───────────────────────────────────────────────────────────
    (80, [
        "contemporary r&b", "neo soul", "quiet storm",
        "new jack swing", "funk soul", "rhythm and blues",
        "motown", "disco", "soul", "r&b", "rnb",
    ], "R&B / Soul"),


    # ── ELETRÔNICA ───────────────────────────────────────────────────────────
    (80, [
        "drum and bass", "dnb", "liquid dnb",
        "psy trance", "psytrance", "dark psy",
        "progressive house", "electro house", "deep house",
        "tech house", "minimal techno", "hard techno",
        "glitch hop", "future bass", "future garage",
        "intelligent dance music", "idm", "brostep",
        "dark electro", "industrial dance",
        "synthwave", "retrowave", "outrun",
        "vaporwave", "lo-fi hip hop", "chillwave",
        "electronic", "electronica", "electro",
        "techno", "trance", "house", "edm",
        "dubstep", "ambient", "lo-fi", "lofi",
        "new wave", "synth-pop", "synthpop",
        "industrial", "rave", "chillout",
        "downtempo", "trip hop", "nightcore",
    ], "Eletrônica"),

    # ── ROCK / METAL ─────────────────────────────────────────────────────────
    (75, [
        "symphonic metal", "folk metal", "viking metal",
        "death metal", "black metal", "doom metal",
        "thrash metal", "power metal", "speed metal",
        "progressive metal", "groove metal", "sludge metal",
        "post-metal", "metalcore", "deathcore",
        "nu metal", "heavy metal",
        "hardcore punk", "post-punk", "pop punk",
        "ska punk", "screamo", "emo", "hardcore", "punk",
        "psychedelic rock", "progressive rock", "art rock",
        "post-rock", "math rock", "shoegaze", "noise rock",
        "stoner rock", "desert rock", "garage rock",
        "folk rock", "country rock", "southern rock",
        "blues rock", "classic rock", "hard rock",
        "alternative rock", "indie rock", "soft rock",
        "britpop", "grunge", "alternative", "indie", "rock",
    ], "Rock"),

    # ── JAZZ / BLUES ─────────────────────────────────────────────────────────
    (65, [
        "bebop", "cool jazz", "free jazz", "fusion jazz",
        "smooth jazz", "soul jazz", "contemporary jazz",
        "delta blues", "chicago blues", "electric blues",
        "jazz blues", "big band", "swing",
        "jazz", "blues",
    ], "Jazz / Blues"),

    # ── CLÁSSICA ─────────────────────────────────────────────────────────────
    (65, [
        "baroque", "chamber music", "neoclassical",
        "contemporary classical", "piano classical",
        "string quartet", "orchestral", "symphony",
        "opera", "classical", "acoustic", 
    ], "Clássica"),

    # ── COUNTRY ──────────────────────────────────────────────────────────────
    (65, [
        "outlaw country", "honky tonk", "nashville sound",
        "country pop", "americana", "bluegrass", "country",
    ], "Country"),

    # ── K-POP / J-POP ────────────────────────────────────────────────────────
    (65, [
        "korean r&b", "korean pop", "mandopop", "c-pop",
        "j-rock", "city pop", "anime", "j-pop", "k-pop",
        "japanese", "korean",
    ], "K-Pop / J-Pop"),

    # ── AFROBEAT ─────────────────────────────────────────────────────────────
    (65, [
        "amapiano", "afro house", "afro soul", "afro fusion",
        "highlife", "afrobeats", "afropop", "afrobeat",
    ], "Afrobeat"),

    # ── POP ── (genérico — avaliado por último) ───────────────────────────────
    (40, [
        "baroque pop", "chamber pop", "dream pop", "art pop",
        "indie pop", "bubblegum pop", "power pop",
        "teen pop", "dance pop", "electropop", "eurobeat",
        "film score", "game soundtrack", "soundtrack",
        "game music", "score", "pop", "video game soundtrack",
    ], "Pop"),
]

UNKNOWN_GENRE = "Outros"


# ─────────────────────────────────────────────────────────────────────────────
# Last.fm
# ─────────────────────────────────────────────────────────────────────────────

def lastfm_tags(artist: str) -> list[str]:
    """Retorna top-tags do Last.fm para um artista (com cache)."""
    key = artist.lower().strip()
    if key in _lastfm_cache:
        return _lastfm_cache[key]

    tags: list[str] = []
    if not LASTFM_API_KEY:
        _lastfm_cache[key] = tags
        return tags

    try:
        r = requests.get(LASTFM_URL, params={
            "method": "artist.getTopTags",
            "artist": artist,
            "api_key": LASTFM_API_KEY,
            "format": "json",
        }, timeout=8)
        if r.ok:
            raw = r.json().get("toptags", {}).get("tag", [])
            # Descarta tags com poucos votos (ruído como "seen live", "favorites")
            tags = [
                t["name"].lower() for t in raw
                if isinstance(t.get("count"), int) and t["count"] >= 10
            ]
    except requests.RequestException as e:
        print(f"  ⚠ Last.fm erro ({artist}): {e}")

    time.sleep(LASTFM_DELAY)
    _lastfm_cache[key] = tags
    return tags


# ─────────────────────────────────────────────────────────────────────────────
# MusicBrainz (fallback)
# ─────────────────────────────────────────────────────────────────────────────

def _mb_get(path: str, params: dict) -> Optional[dict]:
    params["fmt"] = "json"
    for attempt in range(3):
        try:
            r = requests.get(f"{MB_BASE}/{path}", params=params,
                             headers=MB_HEADERS, timeout=10)
            if r.status_code == 429:
                time.sleep(int(r.headers.get("Retry-After", 5)))
                continue
            if r.status_code == 503:
                time.sleep(5)
                continue
            r.raise_for_status()
            return r.json()
        except requests.RequestException:
            time.sleep(2)
    return None


def mb_tags(artist: str) -> list[str]:
    """Retorna tags do MusicBrainz para um artista (com cache)."""
    key = artist.lower().strip()
    if key in _mb_cache:
        return _mb_cache[key]

    tags: list[str] = []
    data = _mb_get("artist", {"query": f'artist:"{artist}"', "limit": 1})
    time.sleep(MB_DELAY)

    if data and data.get("artists"):
        a = data["artists"][0]
        if int(a.get("score", 0)) >= 70 and a.get("id"):
            detail = _mb_get(f"artist/{a['id']}", {"inc": "tags+genres"})
            time.sleep(MB_DELAY)
            if detail:
                raw = detail.get("tags", []) + detail.get("genres", [])
                raw.sort(key=lambda t: t.get("count", 0), reverse=True)
                tags = [t["name"].lower() for t in raw if t.get("name")]

    _mb_cache[key] = tags
    return tags


# ─────────────────────────────────────────────────────────────────────────────
# Classificação
# ─────────────────────────────────────────────────────────────────────────────

def fetch_tags(artist: str) -> list[str]:
    """Last.fm primeiro; MusicBrainz como fallback."""
    tags = lastfm_tags(artist)
    if not tags:
        tags = mb_tags(artist)
    return tags


def score_genres(tags: list[str]) -> str:
    """
    Pontua cada gênero macro com base nas tags agregadas.
    Cada tag percorre o GENRE_MAP e acumula: peso * (1.5 se exato | 1.0 se substring).
    Retorna o gênero com maior pontuação.
    """
    if not tags:
        return UNKNOWN_GENRE

    scores: dict[str, float] = defaultdict(float)
    for tag in tags:
        for weight, keywords, macro in GENRE_MAP:
            for kw in keywords:
                if kw in tag:
                    scores[macro] += weight * (1.5 if kw == tag else 1.0)
                    break  # cada tag conta uma vez por entrada do mapa

    return max(scores, key=scores.__getitem__) if scores else UNKNOWN_GENRE


def split_artists(raw: str) -> list[str]:
    """
    Divide a célula de artistas do CSV em nomes individuais.
    O Exportify separa múltiplos artistas com vírgula.
    Exemplos: "Artista A, Artista B"  →  ["Artista A", "Artista B"]
    """
    return [a.strip() for a in str(raw).split(",") if a.strip()]


# ─────────────────────────────────────────────────────────────────────────────
# Processamento do CSV
# ─────────────────────────────────────────────────────────────────────────────

def detect_columns(df: pd.DataFrame) -> tuple[str, str]:
    """Detecta automaticamente as colunas de artista e faixa no CSV."""
    artist_col = next((c for c in ARTIST_COLS if c in df.columns), None)
    track_col  = next((c for c in TRACK_COLS  if c in df.columns), None)

    if not artist_col or not track_col:
        print("❌ Colunas não identificadas. Colunas encontradas no CSV:")
        for col in df.columns:
            print(f"   • {col}")
        raise SystemExit(1)

    return artist_col, track_col


def process_csv(file_path: str) -> None:
    df = pd.read_csv(file_path)
    total = len(df)
    print(f"🎵 {total} músicas encontradas em '{file_path}'")

    if not LASTFM_API_KEY:
        print("⚠  LASTFM_API_KEY não configurada — usando apenas MusicBrainz (mais lento).")

    artist_col, track_col = detect_columns(df)

    # ── Coleta artistas únicos para minimizar chamadas de API ─────────────────
    # O CSV pode ter múltiplos artistas por linha separados por vírgula
    unique_artists: set[str] = set()
    for raw in df[artist_col]:
        unique_artists.update(split_artists(raw))

    print(f"🔍 Consultando {len(unique_artists)} artistas únicos...\n")

    artist_tags: dict[str, list[str]] = {}
    for i, artist in enumerate(sorted(unique_artists), 1):
        print(f"  [{i:>4}/{len(unique_artists)}] {artist}")
        artist_tags[artist] = fetch_tags(artist)

    # ── Classifica cada faixa ─────────────────────────────────────────────────
    buckets: dict[str, list[str]]  = defaultdict(list)
    unknown: list[str]             = []

    for _, row in df.iterrows():
        artists = split_artists(row[artist_col])
        track   = str(row[track_col])

        # Agrega tags de todos os artistas da faixa
        all_tags: list[str] = []
        for a in artists:
            all_tags.extend(artist_tags.get(a, []))

        genre = score_genres(all_tags)
        label = f"{', '.join(artists)} — {track}"
        buckets[genre].append(label)

        if genre == UNKNOWN_GENRE:
            unknown.append(f"{label}  |  tags: {all_tags[:5]}")

    # ── Resumo e salvamento ───────────────────────────────────────────────────
    print("\n===== RESULTADO DA CLASSIFICAÇÃO =====")
    for genre, tracks in sorted(buckets.items(), key=lambda x: -len(x[1])):
        print(f"  {genre:<28} {len(tracks):>4} músicas")
    print("======================================")

    if unknown:
        print(f"\n⚠  {len(unknown)} músicas em 'Outros' (sem tags reconhecidas):")
        for line in unknown[:15]:
            print(f"   {line}")
        if len(unknown) > 15:
            print(f"   ... e mais {len(unknown) - 15}")

    # Salva arquivos .txt
    out_dir = "playlists_geradas"
    os.makedirs(out_dir, exist_ok=True)

    for genre, tracks in sorted(buckets.items()):
        fname = os.path.join(out_dir, f"{genre.replace('/', '_')}.txt")
        with open(fname, "w", encoding="utf-8") as f:
            f.write("\n".join(tracks) + "\n")

    print(f"\n✅ Arquivos salvos em '{out_dir}/'")
    print("   Use o Chosic (chosic.com) ou Spotlistr para recriar as playlists no Spotify.")


# ─────────────────────────────────────────────────────────────────────────────
# Entry point
# ─────────────────────────────────────────────────────────────────────────────

if __name__ == "__main__":
    # Procura liked.csv ou qualquer .csv na pasta atual
    csv_file = "liked.csv"
    if not os.path.exists(csv_file):
        for f in os.listdir("."):
            if f.endswith(".csv"):
                csv_file = f
                break

    if os.path.exists(csv_file):
        print(f"🚀 Iniciando: {csv_file}\n")
        process_csv(csv_file)
    else:
        print("❌ Nenhum arquivo .csv encontrado.")
        print("   Coloque o 'liked.csv' (exportado pelo Exportify) na mesma pasta do script.")
