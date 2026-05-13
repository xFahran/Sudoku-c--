#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <optional>
#include <array>
#include <vector>
#include <random>
#include <chrono>

class SudokuDelegate final : public QStyledItemDelegate {
public:
    explicit SudokuDelegate(QObject *parent = nullptr) : QStyledItemDelegate(parent) {}

    QWidget *createEditor(QWidget *parent, const QStyleOptionViewItem &, const QModelIndex &) const override {
        auto *le = new QLineEdit(parent);
        le->setMaxLength(1);
        le->setAlignment(Qt::AlignCenter);
        le->setValidator(new QRegularExpressionValidator(QRegularExpression(QStringLiteral("^[1-9]?$")), le));
        QPalette pal = le->palette();
        pal.setColor(QPalette::Base, QColor("#2b2b2b"));
        pal.setColor(QPalette::Text, Qt::white);
        le->setPalette(pal);
        le->setFrame(false);
        le->setAutoFillBackground(true);
        return le;
    }

    void setEditorData(QWidget *editor, const QModelIndex &index) const override {
        if (auto *le = qobject_cast<QLineEdit*>(editor)) {
            le->setText(index.data(Qt::EditRole).toString());
            le->selectAll();
        }
    }

    void setModelData(QWidget *editor, QAbstractItemModel *model, const QModelIndex &index) const override {
        if (auto *le = qobject_cast<QLineEdit*>(editor)) {
            model->setData(index, le->text().trimmed(), Qt::EditRole);
        }
    }

    void paint(QPainter *p, const QStyleOptionViewItem &opt, const QModelIndex &idx) const override {
        p->save();
        const int r = idx.row();
        const int c = idx.column();

        const bool alt = ((r/3 + c/3) % 2) != 0;
        QColor bg = alt ? QColor("#2f2f2f") : QColor("#262626");
        if (opt.state.testFlag(QStyle::State_Selected)) bg = QColor("#3a4a5a");
        p->fillRect(opt.rect, bg);

        const QString text = idx.data(Qt::DisplayRole).toString();
        QFont f = opt.font;
        const bool isGiven = idx.data(Qt::UserRole).toBool();
        f.setBold(isGiven);
        f.setPointSize(14);
        p->setFont(f);
        p->setPen(Qt::white);
        p->drawText(opt.rect, Qt::AlignCenter, text);

        QPen penThin(QColor("#5a5a5a")); penThin.setWidth(1);
        p->setPen(penThin);
        p->drawRect(opt.rect.adjusted(0,0,-1,-1));

        QPen penThick(QColor("#aaaaaa")); penThick.setWidth(2);
        p->setPen(penThick);
        const QRect rc = opt.rect;
        if (c % 3 == 0) p->drawLine(rc.topLeft(),    rc.bottomLeft());
        if (r % 3 == 0) p->drawLine(rc.topLeft(),    rc.topRight());
        if (c % 3 == 2) p->drawLine(rc.topRight(),   rc.bottomRight());
        if (r % 3 == 2) p->drawLine(rc.bottomLeft(), rc.bottomRight());

        p->restore();
    }
};

namespace {
struct SudokuSolver {
    using Grid = std::array<std::array<uint8_t, 9>, 9>;

    std::array<uint16_t, 9> rowMask{};
    std::array<uint16_t, 9> colMask{};
    std::array<uint16_t, 9> boxMask{};

    static constexpr uint16_t DIGITS_MASK = 0x3FE; // bits 1..9

    static constexpr int boxIndex(int r, int c) noexcept { return (r/3)*3 + (c/3); }
    static constexpr uint16_t bit(int d) noexcept { return static_cast<uint16_t>(1u << d); }

    void initMasks(const Grid &g) {
        rowMask.fill(0); colMask.fill(0); boxMask.fill(0);
        for (int r = 0; r < 9; ++r) {
            for (int c = 0; c < 9; ++c) {
                const uint8_t v = g[r][c];
                if (v >= 1 && v <= 9) {
                    const uint16_t b = bit(v);
                    rowMask[r] |= b;
                    colMask[c] |= b;
                    boxMask[boxIndex(r, c)] |= b;
                }
            }
        }
    }

    struct Choice { int r; int c; uint16_t cand; };
    [[nodiscard]] std::optional<Choice> pickCell(const Grid &g) const {
        int bestR = -1, bestC = -1; uint16_t bestCand = 0; int bestCount = 10;
        for (int r = 0; r < 9; ++r) {
            for (int c = 0; c < 9; ++c) {
                if (g[r][c] != 0) continue;
                const uint16_t used = rowMask[r] | colMask[c] | boxMask[boxIndex(r, c)];
                const uint16_t cand = static_cast<uint16_t>(DIGITS_MASK & ~used);
                if (cand == 0) return std::nullopt;

#if defined(__GNUC__) || defined(__clang__)
                const int count = __builtin_popcount(cand);
#else
                uint16_t x = cand; int count = 0; while (x) { x &= static_cast<uint16_t>(x - 1); ++count; }
#endif
                if (count < bestCount) {
                    bestCount = count; bestR = r; bestC = c; bestCand = cand;
                    if (count == 1) goto done;
                }
            }
        }
    done:
        if (bestR < 0) return std::nullopt;
        return Choice{bestR, bestC, bestCand};
    }

    bool dfs(Grid &g) {
        auto choice = pickCell(g);
        if (!choice.has_value()) {
            // si aucune case vide restante, c'est résolu
            for (const auto &row : g) for (uint8_t v : row) if (v == 0) return false;
            return true;
        }
        const int r = choice->r, c = choice->c, bi = boxIndex(r, c);
        const uint16_t cand = choice->cand;

        for (int d = 1; d <= 9; ++d) {
            const uint16_t b = bit(d);
            if ((cand & b) == 0) continue;

            g[r][c] = static_cast<uint8_t>(d);
            rowMask[r] |= b; colMask[c] |= b; boxMask[bi] |= b;

            if (dfs(g)) return true;

            g[r][c] = 0;
            rowMask[r] &= static_cast<uint16_t>(~b);
            colMask[c] &= static_cast<uint16_t>(~b);
            boxMask[bi] &= static_cast<uint16_t>(~b);
        }
        return false;
    }

    bool solve(Grid &g) { initMasks(g); return dfs(g); }
};
}


namespace {
// Coordonnée lisible pour l'humain
static inline QString posStr(int r, int c) {
    return QStringLiteral("L%1,C%2").arg(r + 1).arg(c + 1);
}
}

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), ui(new Ui::MainWindow) {
    ui->setupUi(this);
    setupTable();

    // Connexions modernes
    connect(ui->btnSolve,  &QPushButton::clicked, this, &MainWindow::onSolve);
    connect(ui->btnClear,  &QPushButton::clicked, this, &MainWindow::onClear);
    connect(ui->btnSample, &QPushButton::clicked, this, &MainWindow::onExample);

    // Raccourcis clavier (connect proprement)
    auto *scSolve  = new QShortcut(QKeySequence(Qt::CTRL | Qt::Key_R), this);
    auto *scClear  = new QShortcut(QKeySequence(Qt::CTRL | Qt::Key_L), this);
    auto *scSample = new QShortcut(QKeySequence(Qt::CTRL | Qt::Key_E), this);
    connect(scSolve,  &QShortcut::activated, this, &MainWindow::onSolve);
    connect(scClear,  &QShortcut::activated, this, &MainWindow::onClear);
    connect(scSample, &QShortcut::activated, this, &MainWindow::onExample);
}

MainWindow::~MainWindow() {
    delete ui;
}

// ---------------------------- Helpers UI ----------------------------
void MainWindow::setStatusInfo(const QString &msg) const {
    ui->lblStatus->setStyleSheet(QStringLiteral("color:#d0ffd0;")); // vert soft
    ui->lblStatus->setText(msg);
}
void MainWindow::setStatusWarn(const QString &msg) const {
    ui->lblStatus->setStyleSheet(QStringLiteral("color:#ffd080;")); // orange
    ui->lblStatus->setText(msg);
}
void MainWindow::setStatusError(const QString &msg) const {
    ui->lblStatus->setStyleSheet(QStringLiteral("color:#ff9aa2;")); // rouge rosé
    ui->lblStatus->setText(msg);
}

void MainWindow::setupTable() {
    auto *t = ui->table;

    t->setRowCount(9);
    t->setColumnCount(9);
    t->setItemDelegate(new SudokuDelegate(t));
    t->horizontalHeader()->setVisible(false);
    t->verticalHeader()->setVisible(false);
    t->setSelectionMode(QAbstractItemView::SingleSelection);
    t->setSelectionBehavior(QAbstractItemView::SelectItems);
    t->setEditTriggers(QAbstractItemView::DoubleClicked
                       | QAbstractItemView::SelectedClicked
                       | QAbstractItemView::EditKeyPressed);

    // Taille carrée raisonnable
    for (int i = 0; i < 9; ++i) {
        t->setRowHeight(i, 44);
        t->setColumnWidth(i, 44);
    }

    // Police grid par défaut
    QFont f = t->font();
    f.setPointSize(14);
    t->setFont(f);

    // Crée les items
    for (int r = 0; r < 9; ++r) {
        for (int c = 0; c < 9; ++c) {
            t->setItem(r, c, makeItem());
            given[r][c] = false;
        }
    }

    ui->lblStatus->clear();
}

QTableWidgetItem* MainWindow::makeItem() const {
    auto *it = new QTableWidgetItem;
    it->setTextAlignment(Qt::AlignCenter);
    it->setFlags(Qt::ItemIsSelectable | Qt::ItemIsEnabled | Qt::ItemIsEditable);
    it->setData(Qt::UserRole, false); // par défaut, pas une "donnée initiale"
    return it;
}

// --------------------- Lecture/écriture de la grille ---------------------
struct ParseIssue {
    enum Kind { NonDigit, OutOfRange } kind;
    int r;
    int c;
    QString token;
};

[[nodiscard]] MainWindow::Grid MainWindow::readGrid(bool &ok, QString &err) const {
    ok = true; err.clear();
    Grid g{};
    std::vector<ParseIssue> issues;
    for (int r = 0; r < 9; ++r) {
        for (int c = 0; c < 9; ++c) {
            const QString s = ui->table->item(r, c)->text().trimmed();
            if (s.isEmpty()) { g[r][c] = 0; continue; }
            bool conv = false;
            const int v = s.toInt(&conv);
            if (!conv) {
                issues.push_back({ParseIssue::NonDigit, r, c, s});
                g[r][c] = 0;
                continue;
            }
            if (v < 1 || v > 9) {
                issues.push_back({ParseIssue::OutOfRange, r, c, s});
                g[r][c] = 0;
                continue;
            }
            g[r][c] = static_cast<uint8_t>(v);
        }
    }
    if (!issues.empty()) {
        ok = false;
        // On construit un message précis et concis, max 5 positions listées
        QStringList parts;
        const int n = static_cast<int>(std::min<size_t>(issues.size(), 5));
        for (int i = 0; i < n; ++i) {
            const auto &is = issues[i];
            const QString k = (is.kind == ParseIssue::NonDigit) ? QStringLiteral("caractère invalide")
                                                                : QStringLiteral("valeur hors plage");
            parts << QStringLiteral("%1 (%2=%3)").arg(k, posStr(is.r, is.c), is.token);
        }
        if (static_cast<int>(issues.size()) > n)
            parts << QStringLiteral("… et %1 autres").arg(issues.size() - n);
        err = QStringLiteral("Entrées invalides: %1. Utilise uniquement 1..9 ou vide.")
                  .arg(parts.join(QStringLiteral(", ")));
    }
    return g;
}

void MainWindow::writeGrid(const Grid &grid) {
    for (int r = 0; r < 9; ++r) {
        for (int c = 0; c < 9; ++c) {
            auto *it = ui->table->item(r, c);
            const uint8_t v = grid[r][c];
            it->setText(v == 0 ? QString() : QString::number(v));
        }
    }
}

void MainWindow::markGivensFromTable() {
    for (int r = 0; r < 9; ++r) {
        for (int c = 0; c < 9; ++c) {
            const bool isGiven = !ui->table->item(r, c)->text().trimmed().isEmpty();
            given[r][c] = isGiven;
            ui->table->item(r, c)->setData(Qt::UserRole, isGiven);
        }
    }
}

void MainWindow::applyGivenFonts() {
    for (int r = 0; r < 9; ++r) {
        for (int c = 0; c < 9; ++c) {
            auto *it = ui->table->item(r, c);
            QFont f = it->font();
            f.setBold(given[r][c]);
            it->setFont(f);
        }
    }
}

// --------------------- Validation avancée de la grille ---------------------
struct Conflict {
    enum Type { RowDup, ColDup, BoxDup } type;
    int index;  // ligne/col/boîte index
    int value;  // valeur en doublon
};

[[nodiscard]] static std::optional<Conflict> findConflict(const MainWindow::Grid &g) {
    std::array<uint16_t, 9> row{}; row.fill(0);
    std::array<uint16_t, 9> col{}; col.fill(0);
    std::array<uint16_t, 9> box{}; box.fill(0);

    auto bit = [](int d) { return static_cast<uint16_t>(1u << d); };
    auto bix = [](int r, int c) { return (r/3)*3 + (c/3); };

    for (int r = 0; r < 9; ++r) {
        for (int c = 0; c < 9; ++c) {
            const int v = g[r][c];
            if (v == 0) continue;
            const uint16_t b = bit(v);
            const int bi = bix(r, c);
            if (row[r] & b) return Conflict{Conflict::RowDup, r, v};
            if (col[c] & b) return Conflict{Conflict::ColDup, c, v};
            if (box[bi] & b) return Conflict{Conflict::BoxDup, bi, v};
            row[r] |= b; col[c] |= b; box[bi] |= b;
        }
    }
    return std::nullopt;
}

// --------------------- Banque d'exemples et tirage aléatoire ---------------------
// 8 grilles variées (difficultés et patterns différents)
static MainWindow::Grid sampleAt(int i) {
    using G = MainWindow::Grid;
    static const std::array<G, 8> SAMPLES{{
        G{{ {{5,3,0, 0,7,0, 0,0,0}}, {{6,0,0, 1,9,5, 0,0,0}}, {{0,9,8, 0,0,0, 0,6,0}},
           {{8,0,0, 0,6,0, 0,0,3}}, {{4,0,0, 8,0,3, 0,0,1}}, {{7,0,0, 0,2,0, 0,0,6}},
           {{0,6,0, 0,0,0, 2,8,0}}, {{0,0,0, 4,1,9, 0,0,5}}, {{0,0,0, 0,8,0, 0,7,9}} }},
        G{{ {{0,0,0, 2,6,0, 7,0,1}}, {{6,8,0, 0,7,0, 0,9,0}}, {{1,9,0, 0,0,4, 5,0,0}},
           {{8,2,0, 1,0,0, 0,4,0}}, {{0,0,4, 6,0,2, 9,0,0}}, {{0,5,0, 0,0,3, 0,2,8}},
           {{0,0,9, 3,0,0, 0,7,4}}, {{0,4,0, 0,5,0, 0,3,6}}, {{7,0,3, 0,1,8, 0,0,0}} }},
        G{{ {{0,2,0, 6,0,8, 0,0,0}}, {{5,8,0, 0,0,9, 7,0,0}}, {{0,0,0, 0,4,0, 0,0,0}},
           {{3,7,0, 0,0,0, 5,0,0}}, {{6,0,0, 0,0,0, 0,0,4}}, {{0,0,8, 0,0,0, 0,1,3}},
           {{0,0,0, 0,2,0, 0,0,0}}, {{0,0,9, 8,0,0, 0,3,6}}, {{0,0,0, 3,0,6, 0,9,0}} }},
        G{{ {{0,0,0, 0,0,0, 0,1,2}}, {{0,0,0, 0,0,0, 0,0,0}}, {{0,0,1, 0,0,0, 0,0,0}},
           {{0,0,0, 0,6,0, 0,0,0}}, {{0,0,0, 0,0,0, 0,0,0}}, {{0,0,0, 0,0,0, 0,0,0}},
           {{0,0,0, 0,0,0, 0,0,0}}, {{7,0,0, 0,0,0, 0,0,0}}, {{9,0,0, 0,0,0, 0,0,0}} }},
        G{{ {{1,0,0, 0,0,7, 0,9,0}}, {{0,3,0, 0,2,0, 0,0,8}}, {{0,0,9, 6,0,0, 5,0,0}},
           {{0,0,5, 3,0,0, 9,0,0}}, {{0,1,0, 0,8,0, 0,0,2}}, {{6,0,0, 0,0,4, 0,0,0}},
           {{3,0,0, 0,0,0, 0,1,0}}, {{0,4,0, 0,0,0, 0,0,7}}, {{0,0,7, 0,0,0, 3,0,0}} }},
        G{{ {{0,0,0, 0,0,0, 2,0,0}}, {{0,8,0, 0,0,7, 0,9,0}}, {{6,0,2, 0,0,0, 0,0,0}},
           {{0,0,0, 0,4,0, 0,0,3}}, {{0,0,1, 0,0,0, 0,0,0}}, {{0,0,0, 0,0,0, 0,0,0}},
           {{0,0,0, 6,0,0, 0,0,0}}, {{0,0,0, 0,0,0, 0,0,0}}, {{0,0,0, 0,0,0, 0,0,0}} }},
        G{{ {{0,0,0, 7,0,0, 0,0,0}}, {{1,0,0, 0,0,0, 0,0,0}}, {{0,0,0, 4,3,0, 2,0,0}},
           {{0,0,0, 0,0,0, 0,0,6}}, {{0,0,0, 5,0,9, 0,0,0}}, {{0,0,4, 0,0,0, 0,0,0}},
           {{0,0,0, 0,8,1, 0,0,0}}, {{0,0,0, 0,0,0, 0,4,0}}, {{0,0,0, 0,0,0, 0,0,0}} }},
        G{{ {{8,0,0, 0,0,0, 0,0,0}}, {{0,0,3, 6,0,0, 0,0,0}}, {{0,7,0, 0,9,0, 2,0,0}},
           {{0,5,0, 0,0,7, 0,0,0}}, {{0,0,0, 0,4,5, 7,0,0}}, {{0,0,0, 1,0,0, 0,3,0}},
           {{0,0,1, 0,0,0, 0,6,8}}, {{0,0,8, 5,0,0, 0,1,0}}, {{0,9,0, 0,0,0, 4,0,0}} }}
    }};
    return SAMPLES[static_cast<size_t>(i % static_cast<int>(SAMPLES.size()))];
}

MainWindow::Grid MainWindow::randomExample() {
    // RNG basé sur le temps, stable et thread-safe
    const auto seed = static_cast<uint64_t>(
        std::chrono::high_resolution_clock::now().time_since_epoch().count());
    std::mt19937_64 rng(seed);
    std::uniform_int_distribution<int> dist(0, 7);
    return sampleAt(dist(rng));
}

// ----------------------------- Slots -----------------------------
void MainWindow::onSolve() {
    bool ok = false;
    QString err;
    Grid g = readGrid(ok, err);

    if (!ok) {
        setStatusError(err);
        // on sélectionne la première case douteuse si possible
        // (on scanne vite pour trouver un token invalide ou hors plage)
        for (int r = 0; r < 9; ++r) {
            for (int c = 0; c < 9; ++c) {
                const QString s = ui->table->item(r, c)->text().trimmed();
                if (!s.isEmpty()) {
                    bool conv = false; int v = s.toInt(&conv);
                    if (!conv || v < 1 || v > 9) {
                        ui->table->setCurrentCell(r, c);
                        return;
                    }
                }
            }
        }
        return;
    }

    if (auto conflict = findConflict(g)) {
        const auto &cf = *conflict;
        switch (cf.type) {
        case Conflict::RowDup:
            setStatusError(QStringLiteral("Conflit: doublon %1 sur la ligne %2. Corrige avant de résoudre.")
                               .arg(cf.value).arg(cf.index + 1));
            break;
        case Conflict::ColDup:
            setStatusError(QStringLiteral("Conflit: doublon %1 sur la colonne %2. Corrige avant de résoudre.")
                               .arg(cf.value).arg(cf.index + 1));
            break;
        case Conflict::BoxDup:
            setStatusError(QStringLiteral("Conflit: doublon %1 dans le bloc %2 (3x3). Corrige avant de résoudre.")
                               .arg(cf.value).arg(cf.index + 1));
            break;
        }
        return;
    }

    SudokuSolver solver;
    if (!solver.solve(g)) {
        // Ici, on sait que l'entrée est propre mais insoluble
        setStatusWarn(QStringLiteral("Aucune solution trouvée. Ta grille est cohérente mais impossible. Vérifie tes données."));
        return;
    }

    writeGrid(g);
    markGivensFromTable();  // gje garde le gras initial pour l’aspect "données de départ"
    applyGivenFonts();
    setStatusInfo(QStringLiteral("Résolu."));
}

void MainWindow::onClear() {
    for (int r = 0; r < 9; ++r) {
        for (int c = 0; c < 9; ++c) {
            auto *it = ui->table->item(r, c);
            it->setText({});
            it->setData(Qt::UserRole, false);
            given[r][c] = false;
            QFont f = it->font(); f.setBold(false); it->setFont(f);
        }
    }
    ui->lblStatus->setStyleSheet({});
    ui->lblStatus->clear();
}

void MainWindow::onExample() {
    Grid g = randomExample();
    writeGrid(g);
    markGivensFromTable();
    applyGivenFonts();
    setStatusInfo(QStringLiteral("Exemple chargé. Bonne chance, héro du pavé numérique."));
}
