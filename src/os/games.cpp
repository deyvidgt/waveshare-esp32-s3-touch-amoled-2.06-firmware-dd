// 10 jogos originais.
#include "system.h"
#include <stdlib.h>

namespace os {

static int rnd(int n) { return sys.hal->rnd() % n; }
static void record(uint32_t& best, uint32_t v) { if (v > best) { best = v; sys.saveScores(); } }
static void scoreBar(Canvas& c, const char* title, uint32_t score, uint32_t best) {
  header(c, title);
  char s[32];
  snprintf(s, sizeof(s), "%u", (unsigned)score);
  c.text(W - 38, 32, s, F24, sys.theme().accent, RIGHT);
  snprintf(s, sizeof(s), "rec. %u", (unsigned)best);
  c.text(W - 38, 58, s, F14, sys.theme().dim, RIGHT);
}
static void overlay(Canvas& c, const char* t, const char* sub) {
  c.round(45, 185, W - 90, 150, 40, rgb(20, 22, 32), 235);
  c.text(W / 2, 236, t, F34, WHITE);
  c.text(W / 2, 290, sub, F18, sys.theme().accent);
}

// ---------------------------------------------------------------- 2048
struct G2048 : Screen {
  uint16_t b[4][4];
  uint32_t score = 0;
  bool over = false, started = false;
  void reset() { memset(b, 0, sizeof(b)); score = 0; over = false; started = true; spawn(); spawn(); }
  void enter() override { if (!started || over) reset(); }
  void spawn() {
    int free[16], n = 0;
    for (int i = 0; i < 16; i++) if (!b[i / 4][i % 4]) free[n++] = i;
    if (!n) return;
    int i = free[rnd(n)];
    b[i / 4][i % 4] = rnd(10) ? 2 : 4;
  }
  uint16_t& cell(int dir, int line, int k) {
    switch (dir) {
      case SW_LEFT: return b[line][k];
      case SW_RIGHT: return b[line][3 - k];
      case SW_UP: return b[k][line];
      default: return b[3 - k][line];
    }
  }
  bool move(int dir) {
    bool changed = false;
    for (int l = 0; l < 4; l++) {
      uint16_t out[4] = {0};
      int n = 0;
      bool merged = false;
      for (int k = 0; k < 4; k++) {
        uint16_t v = cell(dir, l, k);
        if (!v) continue;
        if (n && out[n - 1] == v && !merged) { out[n - 1] *= 2; score += out[n - 1]; merged = true; }
        else { out[n++] = v; merged = false; }
      }
      for (int k = 0; k < 4; k++) {
        if (cell(dir, l, k) != out[k]) changed = true;
        cell(dir, l, k) = out[k];
      }
    }
    return changed;
  }
  bool stuck() {
    for (int r = 0; r < 4; r++)
      for (int c = 0; c < 4; c++)
        if (!b[r][c] || (c < 3 && b[r][c] == b[r][c + 1]) || (r < 3 && b[r][c] == b[r + 1][c])) return false;
    return true;
  }
  void draw(Canvas& c) override {
    scoreBar(c, "2048", score, sys.scores.best2048);
    c.round(11, 92, 388, 388, 26, rgb(34, 36, 46));
    for (int r = 0; r < 4; r++)
      for (int k = 0; k < 4; k++) {
        int x = 19 + k * 94, y = 100 + r * 94;
        uint16_t v = b[r][k];
        int lv = 0;
        for (int t = v; t > 1; t >>= 1) lv++;
        c.round(x, y, 90, 90, 18, v ? hsv(210 + lv * 33, 190, 140 + lv * 10) : rgb(48, 50, 62));
        if (v) {
          char s[8];
          snprintf(s, sizeof(s), "%u", v);
          c.text(x + 45, y + 45, s, v < 1000 ? F34 : F24, WHITE);
        }
      }
    if (over) { overlay(c, "Fim de jogo", "Toque para recome\u00e7ar"); sys.hit(0, 90, W, H - 90, 1); }
  }
  bool swipe(Dir d) override {
    if (!over && move(d)) { spawn(); sys.beep(900, 15); record(sys.scores.best2048, score); over = stuck(); }
    sys.redraw();
    return true;
  }
  void action(int id) override { if (id == 1) reset(); }
} g2048;

// Base para jogos em tempo real com controle por toque
struct ActionGame : Screen {
  bool over = false, run = false;
  uint32_t score = 0, acc = 0;
  uint32_t refreshMs() override { return 33; }
  bool keepAwake() override { return run && !over; }
  bool grab(int, int y) override { return y > 76; }
  virtual void reset() = 0;
  void enter() override { reset(); over = run = false; score = 0; acc = 0; }
};

// ---------------------------------------------------------------- Cobrinha
struct Snake : ActionGame {
  static constexpr int COLS = 15, ROWS = 16, S = 26;
  uint8_t x[COLS * ROWS], y[COLS * ROWS];
  int len, dx, dy, ndx, ndy, fx, fy, tx, ty;
  void reset() override {
    len = 3;
    for (int i = 0; i < len; i++) { x[i] = 7 - i; y[i] = 8; }
    dx = ndx = 1;
    dy = ndy = 0;
    food();
  }
  void food() {
    bool bad = true;
    while (bad) {
      fx = rnd(COLS);
      fy = rnd(ROWS);
      bad = false;
      for (int i = 0; i < len; i++) if (x[i] == fx && y[i] == fy) bad = true;
    }
  }
  void touch(int px, int py, bool down) override {
    static bool was = false;
    if (down && !was) { tx = px; ty = py; if (over) { enter(); } run = true; }
    if (down) {
      int ax = px - tx, ay = py - ty;
      if (abs(ax) > 24 || abs(ay) > 24) {
        if (abs(ax) > abs(ay)) { if (!dx) { ndx = ax > 0 ? 1 : -1; ndy = 0; } }
        else if (!dy) { ndy = ay > 0 ? 1 : -1; ndx = 0; }
        tx = px;
        ty = py;
      }
    }
    was = down;
  }
  void tick(uint32_t dt) override {
    if (!run || over) return;
    acc += dt;
    uint32_t step = len > 30 ? 100 : 190 - len * 3;
    if (acc < step) return;
    acc = 0;
    dx = ndx;
    dy = ndy;
    int hx = x[0] + dx, hy = y[0] + dy;
    if (hx < 0 || hy < 0 || hx >= COLS || hy >= ROWS) { over = true; sys.beep(200, 200); return; }
    for (int i = 0; i < len - 1; i++) if (x[i] == hx && y[i] == hy) { over = true; sys.beep(200, 200); return; }
    bool eat = hx == fx && hy == fy;
    if (eat && len < COLS * ROWS - 1) len++;
    for (int i = len - 1; i > 0; i--) { x[i] = x[i - 1]; y[i] = y[i - 1]; }
    x[0] = hx;
    y[0] = hy;
    if (eat) { score++; food(); sys.beep(1600, 25); record(sys.scores.snake, score); }
  }
  void draw(Canvas& c) override {
    scoreBar(c, "Cobrinha", score, sys.scores.snake);
    int ox = (W - COLS * S) / 2, oy = 80;
    c.round(ox - 3, oy - 3, COLS * S + 6, ROWS * S + 6, 12, rgb(18, 26, 20));
    c.circle(ox + fx * S + S / 2, oy + fy * S + S / 2, S / 2 - 3, rgb(255, 80, 70));
    for (int i = len - 1; i >= 0; i--)
      c.round(ox + x[i] * S + 1, oy + y[i] * S + 1, S - 2, S - 2, 9, i ? mix(rgb(90, 230, 110), rgb(30, 110, 70), i * 255 / len) : rgb(170, 255, 170));
    if (over) overlay(c, "Fim de jogo", "Toque para recome\u00e7ar");
    else if (!run) overlay(c, "Cobrinha", "Arraste para guiar");
  }
} snake;

// ---------------------------------------------------------------- Tijolos
struct Bricks : ActionGame {
  float bx, by, vx, vy, pad = W / 2;
  bool br[5][7];
  int lives, lv;
  void wall() { for (auto& r : br) for (bool& v : r) v = true; }
  void serve() { bx = pad; by = 420; vx = rnd(2) ? 0.17f : -0.17f; vy = -(0.27f + lv * 0.03f); run = false; }
  void reset() override { lives = 3; lv = 0; wall(); pad = W / 2; serve(); }
  void touch(int px, int, bool down) override {
    pad = px < 52 ? 52 : px > W - 52 ? W - 52 : px;
    if (!run) bx = pad;
    if (!down) { if (over) enter(); else run = true; }
  }
  void tick(uint32_t dt) override {
    if (!run || over) return;
    if (dt > 60) dt = 60;
    for (uint32_t i = 0; i < dt; i += 4) {
      bx += vx * 4;
      by += vy * 4;
      if (bx < 9) { bx = 9; vx = fabsf(vx); }
      if (bx > W - 9) { bx = W - 9; vx = -fabsf(vx); }
      if (by < 86) { by = 86; vy = fabsf(vy); }
      if (vy > 0 && by >= 444 && by <= 460 && fabsf(bx - pad) < 60) { vy = -fabsf(vy); vx = (bx - pad) / 160.0f; sys.beep(700, 15); }
      if (by > H) {
        if (--lives == 0) over = true;
        else serve();
        sys.beep(220, 150);
        return;
      }
      int col = (int)(bx - 9) / 56, r = (int)(by - 110) / 30;
      if (by >= 110 && r < 5 && col >= 0 && col < 7 && br[r][col]) {
        br[r][col] = false;
        vy = -vy;
        score += 10;
        record(sys.scores.bricks, score);
        sys.beep(1200 + r * 120, 15);
        bool any = false;
        for (auto& rr : br) for (bool v : rr) any |= v;
        if (!any) { lv++; wall(); serve(); return; }
      }
    }
  }
  void draw(Canvas& c) override {
    scoreBar(c, "Tijolos", score, sys.scores.bricks);
    for (int r = 0; r < 5; r++)
      for (int k = 0; k < 7; k++)
        if (br[r][k]) c.round(11 + k * 56, 112 + r * 30, 52, 26, 8, hsv(r * 55 + lv * 40, 200, 240));
    c.round((int)pad - 52, 452, 104, 16, 8, sys.theme().accent);
    c.circle(bx, by, 9, WHITE);
    for (int i = 0; i < lives; i++) c.circle(W / 2 - 22 + i * 22, 486, 6, rgb(255, 90, 90));
    if (over) overlay(c, "Fim de jogo", "Toque para recome\u00e7ar");
    else if (!run) c.text(W / 2, 360, "Arraste e solte para lan\u00e7ar", F18, sys.theme().dim);
  }
} bricks;

// ---------------------------------------------------------------- Voo
struct Bird : ActionGame {
  float y, vy, px[3];
  int gap[3];
  bool was = false;
  void reset() override {
    y = 250;
    vy = 0;
    for (int i = 0; i < 3; i++) { px[i] = 460 + i * 210; gap[i] = 190 + rnd(180); }
  }
  void touch(int, int, bool down) override {
    if (down && !was) {
      if (over) enter();
      else { run = true; vy = -0.42f; }
    }
    was = down;
  }
  void tick(uint32_t dt) override {
    if (!run || over) return;
    if (dt > 60) dt = 60;
    vy += 0.00135f * dt;
    y += vy * dt;
    for (int i = 0; i < 3; i++) {
      float before = px[i];
      px[i] -= 0.15f * dt;
      if (before + 70 >= 90 && px[i] + 70 < 90) { score++; record(sys.scores.bird, score); sys.beep(1500, 25); }
      if (px[i] < -70) { px[i] += 630; gap[i] = 190 + rnd(180); }
      if (px[i] < 108 && px[i] + 70 > 72 && (y - 16 < gap[i] - 80 || y + 16 > gap[i] + 80)) over = true;
    }
    if (y > H - 30 || y < 80) over = true;
    if (over) sys.beep(200, 200);
  }
  void draw(Canvas& c) override {
    c.roundGrad(0, 76, W, H - 76, 0, rgb(20, 30, 70), rgb(90, 60, 120));
    for (int i = 0; i < 3; i++) {
      int x = (int)px[i];
      c.round(x, 56, 70, gap[i] - 80 - 56, 18, rgb(70, 200, 190));
      c.round(x, gap[i] + 80, 70, H - gap[i] - 80 + 20, 18, rgb(70, 200, 190));
    }
    c.rect(0, H - 14, W, 14, rgb(40, 30, 60));
    c.circle(90, y, 18, rgb(255, 190, 60));
    c.circle(97, y - 6, 6, WHITE);
    c.circle(99, y - 6, 3, BLACK);
    c.tri(104, y - 1, 120, y + 4, 104, y + 10, rgb(255, 100, 60));
    c.circle(80, y + 4 + (vy < 0 ? 6 : -3), 9, rgb(255, 230, 150));
    scoreBar(c, "Voo", score, sys.scores.bird);
    if (over) overlay(c, "Fim de jogo", "Toque para recome\u00e7ar");
    else if (!run) overlay(c, "Voo", "Toque para bater asas");
  }
} bird;

// ---------------------------------------------------------------- Memoria
struct Memory : Screen {
  uint8_t card[16];
  bool open[16], done[16];
  int a = -1, b = -1, moves = 0, pairs = 0;
  uint32_t hideAt = 0;
  uint32_t refreshMs() override { return 100; }
  void reset() {
    for (int i = 0; i < 16; i++) { card[i] = i / 2; open[i] = done[i] = false; }
    for (int i = 15; i > 0; i--) { int j = rnd(i + 1); uint8_t t = card[i]; card[i] = card[j]; card[j] = t; }
    a = b = -1;
    moves = pairs = 0;
  }
  void enter() override { reset(); }
  void tick(uint32_t) override {
    if (b >= 0 && (int32_t)(sys.hal->ms() - hideAt) >= 0) { open[a] = open[b] = false; a = b = -1; sys.redraw(); }
  }
  void draw(Canvas& c) override {
    static const int ic[8] = {IC_HEART, IC_BOLT, IC_MOON, IC_SUN, IC_MUSIC, IC_PET, IC_BELL, IC_WORLD};
    header(c, "Mem\u00f3ria");
    char s[40];
    snprintf(s, sizeof(s), "%d", moves);
    c.text(W - 34, 40, s, F24, sys.theme().accent, RIGHT);
    for (int i = 0; i < 16; i++) {
      int x = 15 + (i % 4) * 97, y = 86 + (i / 4) * 97;
      bool up = open[i] || done[i];
      c.round(x, y, 89, 89, 22, up ? hsv(card[i] * 45, 170, done[i] ? 110 : 200) : sys.theme().card);
      if (up) icon(c, ic[card[i]], x + 44, y + 44, 48, WHITE);
      sys.hit(x, y, 89, 89, i);
    }
    if (pairs == 8) {
      snprintf(s, sizeof(s), "%d jogadas \u2022 rec. %u", moves, (unsigned)sys.scores.memory);
      overlay(c, "Voc\u00ea venceu!", s);
      sys.hit(0, 90, W, H - 90, 99);
    }
  }
  void action(int i) override {
    if (i == 99) { reset(); return; }
    if (i < 0 || i > 15 || b >= 0 || open[i] || done[i]) return;
    open[i] = true;
    if (a < 0) { a = i; return; }
    moves++;
    if (card[a] == card[i]) {
      done[a] = done[i] = true;
      a = -1;
      sys.beep(1700, 60);
      if (++pairs == 8 && (!sys.scores.memory || (uint32_t)moves < sys.scores.memory)) { sys.scores.memory = moves; sys.saveScores(); }
    } else { b = i; hideAt = sys.hal->ms() + 800; }
  }
} memory;

// ---------------------------------------------------------------- Jogo da velha
struct TicTac : Screen {
  char g[9];
  int result = 0;   // 1 jogador, 2 relogio, 3 empate
  void reset() { memset(g, 0, 9); result = 0; }
  void enter() override { reset(); }
  static int winner(const char* g) {
    static const int L[8][3] = {{0, 1, 2}, {3, 4, 5}, {6, 7, 8}, {0, 3, 6}, {1, 4, 7}, {2, 5, 8}, {0, 4, 8}, {2, 4, 6}};
    for (auto& l : L) if (g[l[0]] && g[l[0]] == g[l[1]] && g[l[1]] == g[l[2]]) return g[l[0]];
    for (int i = 0; i < 9; i++) if (!g[i]) return 0;
    return 3;
  }
  void cpu() {
    for (int who = 2; who >= 1; who--)   // vencer, depois bloquear
      for (int i = 0; i < 9; i++)
        if (!g[i]) { g[i] = who; bool w = winner(g) == who; g[i] = 0; if (w) { g[i] = 2; return; } }
    if (!g[4] && rnd(4)) { g[4] = 2; return; }
    int f[9], n = 0;
    for (int i = 0; i < 9; i++) if (!g[i]) f[n++] = i;
    if (n) g[f[rnd(n)]] = 2;
  }
  void draw(Canvas& c) override {
    header(c, "Velha");
    for (int i = 0; i < 9; i++) {
      int x = 20 + (i % 3) * 126, y = 90 + (i / 3) * 126;
      c.round(x, y, 118, 118, 28, sys.theme().card);
      if (g[i] == 1) { c.line(x + 32, y + 32, x + 86, y + 86, 12, sys.theme().accent); c.line(x + 86, y + 32, x + 32, y + 86, 12, sys.theme().accent); }
      if (g[i] == 2) c.ring(x + 59, y + 59, 36, 12, rgb(255, 120, 90));
      sys.hit(x, y, 118, 118, i);
    }
    char s[32];
    snprintf(s, sizeof(s), "Vit\u00f3rias: %u", (unsigned)sys.scores.wins);
    c.text(W / 2, 482, s, F14, sys.theme().dim);
    if (result) { overlay(c, result == 1 ? "Voc\u00ea venceu!" : result == 2 ? "O rel\u00f3gio venceu" : "Empate", "Toque para jogar"); sys.hit(0, 90, W, H - 90, 99); }
  }
  void action(int i) override {
    if (i == 99) { reset(); return; }
    if (i < 0 || i > 8 || g[i] || result) return;
    g[i] = 1;
    result = winner(g);
    if (!result) { cpu(); result = winner(g); }
    if (result == 1) { sys.scores.wins++; sys.saveScores(); sys.beep(2000, 120); }
  }
} tictac;

// ---------------------------------------------------------------- Labirinto de inclinacao
struct Maze : ActionGame {
  static constexpr int N = 7, S = 56;
  uint8_t wall[N][N];   // bit0 = parede a direita, bit1 = parede abaixo
  float x, y, vx, vy, tiltX = 0, tiltY = 0;
  uint32_t level = 1;
  bool grab(int, int py) override { return py > 76; }
  void reset() override {
    memset(wall, 3, sizeof(wall));
    bool seen[N][N] = {{false}};
    int st[N * N], n = 1;
    st[0] = 0;
    seen[0][0] = true;
    while (n) {   // busca em profundidade: sempre ha caminho
      int cx = st[n - 1] % N, cy = st[n - 1] / N, opt[4], k = 0;
      static const int D[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
      for (int d = 0; d < 4; d++) {
        int a = cx + D[d][0], b = cy + D[d][1];
        if (a >= 0 && b >= 0 && a < N && b < N && !seen[b][a]) opt[k++] = d;
      }
      if (!k) { n--; continue; }
      int d = opt[rnd(k)], a = cx + D[d][0], b = cy + D[d][1];
      if (d == 0) wall[cy][cx] &= ~1;
      if (d == 1) wall[b][a] &= ~1;
      if (d == 2) wall[cy][cx] &= ~2;
      if (d == 3) wall[b][a] &= ~2;
      seen[b][a] = true;
      st[n++] = b * N + a;
    }
    x = y = S / 2;
    vx = vy = 0;
    run = true;
  }
  void enter() override { level = 1; ActionGame::enter(); run = true; }
  void touch(int px, int py, bool down) override {   // alternativa sem sensor: arraste
    tiltX = down ? (px - W / 2) / 400.0f : 0;
    tiltY = down ? (py - 290) / 400.0f : 0;
  }
  void tick(uint32_t dt) override {
    if (dt > 60) dt = 60;
    float gx = tiltX, gy = tiltY;
    if (gx == 0 && gy == 0 && sys.imuOk) { gx = -sys.ax; gy = sys.ay; }
    for (uint32_t i = 0; i < dt; i += 4) {
      vx = (vx + gx * 0.004f) * 0.99f;
      vy = (vy + gy * 0.004f) * 0.99f;
      float nx = x + vx * 4, ny = y + vy * 4;
      int cx = (int)x / S, cy = (int)y / S;
      const float r = 13;
      if (vx > 0 && (wall[cy][cx] & 1) && nx + r > (cx + 1) * S) { nx = (cx + 1) * S - r; vx = 0; }
      if (vx < 0 && (cx == 0 || (wall[cy][cx - 1] & 1)) && nx - r < cx * S) { nx = cx * S + r; vx = 0; }
      if (vy > 0 && (wall[cy][cx] & 2) && ny + r > (cy + 1) * S) { ny = (cy + 1) * S - r; vy = 0; }
      if (vy < 0 && (cy == 0 || (wall[cy - 1][cx] & 2)) && ny - r < cy * S) { ny = cy * S + r; vy = 0; }
      x = nx < r ? r : nx > N * S - r ? N * S - r : nx;
      y = ny < r ? r : ny > N * S - r ? N * S - r : ny;
      if (x > (N - 1) * S + 10 && y > (N - 1) * S + 10) {
        record(sys.scores.maze, level++);
        sys.beep(2000, 150);
        reset();
        return;
      }
    }
  }
  void draw(Canvas& c) override {
    scoreBar(c, "Labirinto", level, sys.scores.maze);
    int ox = (W - N * S) / 2, oy = 88;
    c.frame(ox - 4, oy - 4, N * S + 8, N * S + 8, 8, 4, sys.theme().accent);
    c.round(ox + (N - 1) * S + 8, oy + (N - 1) * S + 8, S - 16, S - 16, 10, rgb(60, 220, 120));
    for (int r = 0; r < N; r++)
      for (int k = 0; k < N; k++) {
        if (k < N - 1 && (wall[r][k] & 1)) c.round(ox + (k + 1) * S - 3, oy + r * S - 3, 6, S + 6, 3, sys.theme().accent);
        if (r < N - 1 && (wall[r][k] & 2)) c.round(ox + k * S - 3, oy + (r + 1) * S - 3, S + 6, 6, 3, sys.theme().accent);
      }
    c.circle(ox + x, oy + y, 13, WHITE);
  }
} maze;

// ---------------------------------------------------------------- Reflexo
struct Reflex : Screen {
  int state = 0;   // 0 inicio, 1 aguardando, 2 agora!, 3 resultado, 4 queimou
  uint32_t at = 0, result = 0;
  bool was = false;
  uint32_t refreshMs() override { return 100; }
  bool keepAwake() override { return state == 1; }
  void enter() override { state = 0; }
  bool grab(int, int y) override { return y > 76; }
  void touch(int, int, bool down) override {
    if (down && !was) {
      if (state == 1) state = 4;
      else if (state == 2) {
        result = sys.hal->ms() - at;
        state = 3;
        if (!sys.scores.reflex || result < sys.scores.reflex) { sys.scores.reflex = result; sys.saveScores(); }
      } else { state = 1; at = sys.hal->ms() + 1500 + rnd(3000); }
    }
    was = down;
  }
  void tick(uint32_t) override {
    if (state == 1 && (int32_t)(sys.hal->ms() - at) >= 0) { state = 2; at = sys.hal->ms(); sys.redraw(); }
  }
  void draw(Canvas& c) override {
    header(c, "Reflexo");
    Color col = state == 2 ? rgb(40, 210, 90) : state == 1 ? rgb(200, 50, 60) : sys.theme().card;
    c.circle(W / 2, 270, 170, col);
    char s[32];
    if (state == 3) { snprintf(s, sizeof(s), "%u", (unsigned)result); c.text(W / 2, 260, s, F120, WHITE); c.text(W / 2, 350, "ms", F24, WHITE); }
    else c.text(W / 2, 270, state == 0 ? "Toque" : state == 1 ? "Espere..." : state == 2 ? "AGORA!" : "Cedo demais", F34, WHITE);
    snprintf(s, sizeof(s), "Melhor: %u ms", (unsigned)sys.scores.reflex);
    c.text(W / 2, 474, s, F18, sys.theme().dim);
  }
} reflex;

// ---------------------------------------------------------------- Dados
struct Dice : Screen {
  int sides = 6, value = 6, hist[6] = {0}, n = 0;
  uint32_t until = 0;
  bool rolling = false;
  uint32_t refreshMs() override { return rolling ? 60 : 500; }
  void tick(uint32_t) override {
    if (rolling) {
      value = 1 + rnd(sides);
      if ((int32_t)(sys.hal->ms() - until) >= 0) {
        rolling = false;
        memmove(hist + 1, hist, sizeof(int) * 5);
        hist[0] = value;
        if (n < 6) n++;
        sys.beep(1400, 50);
      }
      sys.redraw();
    } else if (sys.imuOk && sys.ax * sys.ax + sys.ay * sys.ay + sys.az * sys.az > 3.2f) roll();   // agitar
  }
  void roll() { rolling = true; until = sys.hal->ms() + 700; }
  void draw(Canvas& c) override {
    header(c, "Dados");
    c.roundGrad(95, 90, 220, 220, 52, sys.theme().accent, sys.theme().accent2);
    if (sides == 6) {
      static const uint16_t P[7] = {0, 0x010, 0x101, 0x111, 0x145, 0x155, 0x16D};
      for (int i = 0; i < 9; i++) if (P[value] & (1 << i)) c.circle(145 + (i % 3) * 60, 140 + (i / 3) * 60, 21, BLACK);
    } else {
      char s[8];
      snprintf(s, sizeof(s), "%d", value);
      c.text(W / 2, 200, s, F120, BLACK);
    }
    sys.hit(95, 90, 220, 220, 1);
    static const int D[5] = {4, 6, 8, 12, 20};
    for (int i = 0; i < 5; i++) {
      char s[8];
      snprintf(s, sizeof(s), "d%d", D[i]);
      button(c, 16 + i * 77, 334, 70, 56, s, D[i] + 100, D[i] == sides ? sys.theme().accent : sys.theme().card, D[i] == sides ? BLACK : WHITE);
    }
    char h[64] = "Toque no dado ou agite";
    if (n) {
      h[0] = 0;
      for (int i = 0; i < n; i++) { char t[8]; snprintf(t, sizeof(t), "%d  ", hist[i]); strcat(h, t); }
    }
    c.text(W / 2, 440, h, F18, sys.theme().dim);
  }
  void action(int id) override {
    if (id == 1) roll();
    if (id >= 100) { sides = id - 100; value = sides; n = 0; }
  }
} dice;

// ---------------------------------------------------------------- Bichinho virtual
struct PetState { uint32_t born, seen; uint8_t food, joy, energy, ver; };
struct Pet : Screen {
  PetState p = {0, 0, 80, 80, 80, 1};
  bool loaded = false;
  uint32_t refreshMs() override { return 66; }
  static uint32_t minutes() {   // minutos aproximados desde 2026, suficiente para idade e fome
    DateTime t = sys.hal->now();
    return ((((t.year - 2026) * 372 + (t.month - 1) * 31 + t.day - 1) * 24 + t.hour) * 60 + t.min);
  }
  static uint8_t sub(uint8_t v, uint32_t d) { return v > d ? v - d : 0; }
  static uint8_t add(uint8_t v, int d) { return v + d > 100 ? 100 : v + d; }
  void enter() override {
    if (!loaded) { PetState s; if (sys.hal->load("pet", &s, sizeof(s)) && s.ver == 1) p = s; loaded = true; }
    uint32_t now = minutes();
    if (!p.born) p.born = p.seen = now;
    uint32_t d = now > p.seen ? (now - p.seen) / 10 : 0;
    if (d) { p.food = sub(p.food, d); p.joy = sub(p.joy, d); p.energy = add(p.energy, d > 100 ? 100 : d); p.seen = now; }
  }
  void leave() override { sys.hal->save("pet", &p, sizeof(p)); }
  void draw(Canvas& c) override {
    header(c, "Bichinho EVO");
    uint32_t age = (minutes() - p.born) / 1440;
    int stage = age < 1 ? 0 : age < 3 ? 1 : age < 7 ? 2 : 3;
    static const char* S[4] = {"Ovo / Bebê", "Criança", "Jovem", "Mestre EVO"};
    char s[48];
    snprintf(s, sizeof(s), "%s \u2022 %u d", S[stage], (unsigned)age);
    c.text(W / 2, 84, s, F14, sys.theme().accent);
    
    float t = sys.hal->ms() / 400.0f;
    bool sad = p.food < 30 || p.joy < 30;
    float cx = W / 2 + sinf(t * 0.5f) * 25, cy = 195 + fabsf(sinf(t)) * (sad ? 2 : -12), r = 48 + stage * 8;
    Color body = sad ? rgb(120, 140, 190) : sys.theme().accent;
    
    // Sombra do pet
    c.circle(W / 2, 260, r * 0.8f, rgb(20, 22, 30), 160);
    
    // Orelhas / Antenas animadas
    c.tri(cx - r * 0.9f, cy - r * 1.1f, cx - r * 0.7f, cy - r * 0.2f, cx - r * 0.2f, cy - r * 0.7f, body);
    c.tri(cx + r * 0.9f, cy - r * 1.1f, cx + r * 0.7f, cy - r * 0.2f, cx + r * 0.2f, cy - r * 0.7f, body);
    
    // Corpo principal com brilho
    c.circle(cx, cy, r, body);
    c.circle(cx - r * 0.3f, cy - r * 0.3f, r * 0.3f, rgb(255, 255, 255), 80);
    
    // Olhos expressivos e piscada
    bool blink = (sys.hal->ms() % 2800) < 120;
    for (int i = -1; i <= 1; i += 2) {
      if (blink) c.line(cx + i * r * 0.38f - 8, cy - 6, cx + i * r * 0.38f + 8, cy - 6, 4, BLACK);
      else { 
        c.circle(cx + i * r * 0.38f, cy - 6, 10, BLACK); 
        c.circle(cx + i * r * 0.38f + 3, cy - 9, 3, WHITE); 
      }
    }
    
    // Bochechas fofas coradas se alegre
    if (p.joy > 65) {
      c.circle(cx - r * 0.5f, cy + 8, 7, rgb(255, 100, 100));
      c.circle(cx + r * 0.5f, cy + 8, 7, rgb(255, 100, 100));
    }
    
    // Boca sorrindo ou triste
    c.arc(cx, cy + (sad ? 28 : 6), 16, 4, sad ? 290 : 120, sad ? 390 : 240, BLACK);

    // Barras de Status Compactas e Elegantes
    const char* L[3] = {"Fome", "Aleg", "Energ"};
    uint8_t v[3] = {p.food, p.joy, p.energy};
    for (int i = 0; i < 3; i++) {
      c.text(32, 292 + i * 26, L[i], F14, WHITE, LEFT);
      progressBar(c, 105, 287 + i * 26, 275, 12, v[i] / 100.0f, v[i] < 30 ? rgb(255, 80, 80) : sys.theme().accent);
    }
    
    button(c, 16, 396, 120, 56, "Comer", 1, sys.theme().card, WHITE, F18);
    button(c, 144, 396, 120, 56, "Brincar", 2, sys.theme().card, WHITE, F18);
    button(c, 272, 436, 120, 56, "Dormir", 3, sys.theme().card, WHITE, F18); // Ajustado para não sobrepor
  }
  void action(int id) override {
    if (id == 1) p.food = add(p.food, 15);
    if (id == 2) { if (p.energy < 10) { sys.toast("Est\u00e1 cansado"); return; } p.joy = add(p.joy, 15); p.energy = sub(p.energy, 10); p.food = sub(p.food, 4); }
    if (id == 3) p.energy = add(p.energy, 30);
    leave();
  }
  void tick(uint32_t) override {
    // Salva o estado periodicamente em segundo plano para evitar perda ao fechar o app
    leave();
  }
} pet;

Screen* gameApp(int ic) {
  switch (ic) {
    case IC_2048: return &g2048;
    case IC_SNAKE: return &snake;
    case IC_BRICKS: return &bricks;
    case IC_BIRD: return &bird;
    case IC_CARDS: return &memory;
    case IC_TICTAC: return &tictac;
    case IC_MAZE: return &maze;
    case IC_BOLT: return &reflex;
    case IC_DICE: return &dice;
    case IC_PET: return &pet;
    default: return nullptr;
  }
}

}  // namespace os
