# AGENTS.md — 在本仓库工作时的约定

给在此仓库工作的 AI 代理（以及新加入的人）的操作约定。
项目本身是什么、怎么本地跑、目录结构，见 [README.md](README.md)；
主题来源与升级，见 [THEME.md](THEME.md)。

---

## 分支与发布

| 分支 | 角色 |
| --- | --- |
| `main` | **只放发布版本**。每次发布一个 squash 提交，历史即发布日志 |
| `develop` | 日常开发，保留完整提交历史 |

### 铁律

- **只在 `develop` 上提交，永不直接改 `main`。** 紧急修复也一样：在 `develop` 上改，
  或从 `main` 开 hotfix 分支、修完合回 `develop`。
  原因：squash 后 `main` 与 `develop` 的提交**内容相同但 SHA 不同**，git 认为它们无关；
  在 `main` 上直接提交会让下次 squash 冲突。
- **第 6 步不能省。** `merge --squash` 不会在 `develop` 留下「已合并」记录，
  必须把 `main` 同步回 `develop`，否则下次 squash 会把旧改动重新当成新改动而冲突
  （已实测复现：`CONFLICT (content)`，因为找不到真正的共同祖先）。

### 发布流程

> ⚠ **第 1 步与第 5 步（要联网的）之前先跑代理检查**，国内直连 GitHub 不稳：
> ```bash
> pwsh -File scripts/ensure-proxy.ps1        # 端口不通会自动拉起 dev-sidecar
> $env:HTTPS_PROXY = 'http://127.0.0.1:31181' # 脚本不改 git config，代理由环境变量传入
> $env:HTTP_PROXY  = $env:HTTPS_PROXY
> ```
> 端口在听**不等于**代理能用（上游节点没连上时 git 仍报 `Failed to connect to
> github.com port 443 via 127.0.0.1`，本机实测过），所以脚本会穿过代理发一次真实请求再判定。

```bash
# 1. 切到 main 并同步远端
git checkout main
git pull origin main

# 2. 把 develop 的全部改动压缩成一个提交
git merge --squash develop

# 3. 提交（写清这次发布了什么）
git commit -m "Release: 合并 develop 功能至 v1.1.0"

# 4. 打附注 tag（-a 而非轻量 tag：含作者/日期/说明，push --follow-tags 能带上）
git tag -a v1.1.0 -m "v1.1.0"

# 5. 推送 main 与 tag（CI 只在 push main 时触发部署）
git push origin main
git push origin v1.1.0

# 6. ★ 关键：把 main 同步回 develop，否则下次发布会冲突
git checkout develop
git merge main
git push origin develop
```

**本站没有版本号文件**——Hugo 构建、页面渲染都不读版本号，所以流程里没有「发布前改版本号」这一步。
（`static/tools/fuel-calculator/VERSION` 是**汽油计算器自己的版本**，与站点发布版本无关，别混用。）

**tag 格式**：`vX.Y.Z`，附注 tag。首个是 `v1.0.0`。

### 改自定义域名后「必须」手动重跑一次部署

`baseURL`、`static/CNAME`、Pages 的自定义域字段全部对上了，站点却仍返回 GitHub 的
404（响应头 `Server: GitHub.com`、正文是一张 404 图），**不是 DNS、也不是证书的问题**：
GitHub 只在自定义域**保存之后**跑的那次部署里，才会把构建产物挂到新的 Host 上。
已实测复现——域名保存前跑的部署虽然 `completed successfully`，`https://<新域>/` 依旧 404；
在工作流页手动重跑一次，几十秒后即 200。

顺带：那次重跑还会让 GitHub 重新签发一次证书（页面上会显示
`Certificate Requested: Detected a change to DNS settings`），期间旧证书仍在服务，
所以 HTTPS 不会中断。

完整顺序：

1. **仓库侧** —— `hugo.toml` 的 `baseURL` 换成新域（从项目站迁出时要**去掉 `/WaiMinutes/`
   子路径**，否则全站链接仍带前缀）；`static/CNAME` 写新域名一行；按上面的发布流程发一次。
2. **DNS 侧** —— 主域 4 条 A 记录指向 GitHub Pages 的 IP
   （`185.199.108.153`／`.109.153`／`.110.153`／`.111.153`）；`www` 用 CNAME 指向
   `<用户名>.github.io.`。三个坑：根域**不能**填 CNAME（面板直接报
   "CNAME cannot be used at the domain root"）；CNAME 的值**必须带尾点**，否则面板当成
   相对名、拼成 `<用户名>.github.io.<zone>.`；一条记录里多行填多个值会报
   "Record values cannot contain control characters"——一条记录一个值。
3. **GitHub Pages 设置** —— Custom domain 填新域并 Save，等 `DNS check successful`、
   证书 3/3 激活（改 DNS 会触发重签，几分钟到十几分钟）。
4. **★ 手动重跑部署** —— Actions → `Deploy to GitHub Pages` → Run workflow → 分支选 `main`。
   跳过这一步，第 3 步做到「域名已绑定、证书可用」也照样 404。
5. **Enforce HTTPS** —— 证书签发前那个勾选框是灰的、点不动；签发后回来勾上，
   1～2 分钟后 `http://` 才会 301 到 `https://`。

自查：

```bash
# 新域是否真的在供页（绕开本机 DNS 缓存与代理）
curl.exe -sS -o NUL -w "%{http_code}\n" "https://<新域>/?cb=$RANDOM"
# DNS 现状（本机可能有负缓存，直接问公共 DNS）
Resolve-DnsName -Name www.<新域> -Type CNAME -Server 8.8.8.8
Resolve-DnsName -Name <新域> -Type A -Server 1.1.1.1
```

（`www` 在本机「不知道这样的主机」多半只是负缓存没到期，GitHub 侧早已正常返回 301。）

面板按钮级步骤（DigitalPlat 委派模式三选、4 条 A 怎么加、www CNAME 的尾点）、
报错原文、完整验收清单与症状对照表见
[`docs/ops/github-pages-custom-domain.md`](docs/ops/github-pages-custom-domain.md)——**改域名时先读它**，
本节只保留必须记住的那条铁律和五步顺序。

## 新文章入库清单（把 md 复制进 `content/` 之后）

用户丢进来一个 `.md`（往往连 frontmatter 都没有）时，**按此顺序做完再构建**：

1. **定落位** —— 看有没有页面资源：有配图/附件就 `content/<专题>/<slug>/index.md`，
   没有就 `content/<专题>/<slug>.md`。文件已在某个目录下时，先确认这个目录本身是否合法
   （无图目录属于历史遗留，不要沿用），路径与文件名决定线上 URL，改名等于换地址。
2. **补 frontmatter** —— 六个字段缺一不可（见下节），`weight` 取专题内最大值 +1，
   新增文章放最后，不重排既有文章的 weight。
3. **正文套编号格式** —— 正文不得重复文章标题；章节用 `# 一、`、`## (一)`、`### 1.`，
   标题上下各留一个空行、不跳级（详见「Markdown 文档格式规则」）。
4. **核对正文事实** —— 教程类尤其要核对命令、参数、路径、版本号：
   对拿不准的命令跑 `--help`、查官方文档或本机实测，**不要照抄原文**；
   实测与原文冲突时按实测结果写（如 `omp update --self` 实际不存在，
   真实参数是 `--check` / `--plugins`）。
5. **补封面** —— `assets/covers/<文件名>.svg`，规格与配色见「封面 SVG」，
   新增的色相要与本专题既有封面区分开；确认前三个 `stop-color` 是 bg 三档、
   第四个是 glow（首页色带按这个顺序取色，写反了会静默变色）。
6. **挂索引与改计数** —— 有总目录页的专题（`软件配置总目录.md` 等）要加条目；
   然后同步**两处**计数：`content/articles.md` 的 `共 N 篇文章 · M 个专题`，
   以及 `README.md` 的目录树注释、专题文章数表、合计句。
7. **验证** —— 构建零警告；抽查新文章页（H1 无重复、TOC 层级正确、封面 URL 可访问）；
   确认专题页与总目录页都列出了新条目。

自查命令：

```bash
hugo --noBuildLock 2>&1 | grep -iE "error|warn"   # 必须无输出（CI 是 --panicOnWarning）
rg -n "^#{1,5} " content/<专题>/<slug>.md          # 标题层级与编号
ls assets/covers/<文件名>.svg                       # 封面存在且与文章同名
```

## Markdown 文档格式规则

`content/` 下所有文章（`.md`）的标题必须遵循以下编号格式和排版规则（定义见 `content/markdown-notes/markdown文件格式规则.md`）：

> 本节只约束**文章**。仓库根目录的说明文档（`AGENTS.md`、`README.md`、`THEME.md`）
> 与 `docs/` 下的过程稿没有 frontmatter，无法「标题只写在 frontmatter 里」，
> 因此不在本规则范围内——它们按普通 Markdown 习惯写 H1 即可。

### 编号格式

| 级别 | 编号格式 | Markdown 层级 | 示例 |
| --- | --- | --- | --- |
| 文档标题 | frontmatter `title` | 不在正文写 | — |
| 一级标题/章节标题 | `一、` `二、` `三、` | H1 (`#`) | `# 一、常见命名法` |
| 二级标题/子章节 | `(一)` `(二)` `(三)` | H2 (`##`) | `## (一) 常见命名法` |
| 三级标题 | `1.` `2.` `3.` | H3 (`###`) | `### 1.1 匈牙利命名法` |
| 四级标题 | `(1)` `(2)` `(3)` | H4 (`####`) | `#### (1) 变量命名` |
| 五级标题 | `①` `②` `③` | H5 (`#####`) | `#####` |

### 排版规则

1. **父子标题间空一行** — 父标题与子标题之间必须有一个空行
2. **禁止跨级** — H1 后可以是 H1（下一章节）或 H2（子章节），H2 后可以是 H2 或 H3，不可跳级
3. **标题上下各一个空行** — 标题上方和下方必须各有一个空行，禁止紧贴内容或其他标题

文档结构惯例：文档标题**只写在 frontmatter `title` 里，正文不再重复书写**（页面已由 `title` 渲染出标题，正文再写一遍就成了重复的 H1）；正文从章节标题 `# 一、标题`（H1）起，其下子标题为 `## (一)`（H2），同级章节为 `# 二、`（H1）。正文没有章节结构（如通篇只有代码块）时，可以一个标题都不写。

## 文章 Frontmatter 与封面

每篇专题文章必须有 YAML frontmatter（`---` 包裹），六个字段缺一不可：

| 字段 | 格式 | 说明 |
| --- | --- | --- |
| `title` | `{专题}{NN} : {描述}`（描述可中可英，如 `JavaScriptNotes01 : 简介`）或中文标题 | 文章标题。正文**不再重复书写**，页面已由它渲染出标题 |
| `weight` | 正整数 | 专题内排序。新增文章取当前最大值 +1，不重排既有文章 |
| `description` | 一句话 | 页描述 / SEO 摘要，同时用作总目录页条目的说明 |
| `date` | `YYYY-MM-DD` | 文章日期，新增文章写当天 |
| `tags` | `["{分类名}"]` | 专题分类名，大小写随专题惯例（`JavaScript`、`TypeScript`、`C++`…），不必逐字等于目录名 |
| `featureimage` | `covers/{文件名}.svg` | 封面 SVG，与文章同名（见下） |

frontmatter 之后空一行再写正文；正文从章节标题起（见「Markdown 文档格式规则」）。

### 文章存放形式（leaf bundle / 散页）

**判断标准是有没有页面资源（配图、附件），不是别的**：

- **有页面资源 → leaf bundle**：`content/<专题>/<slug>/index.md`，资源与正文放同一目录，
  正文用相对文件名引用（`![alt](figure01.webp)`）。同目录放打包源码、附件时同理
- **没有页面资源 → 单文件散页**：`content/<专题>/<slug>.md`，不要为它建目录
- 两种形式**线上 URL、封面、列表、首页计数完全一致**（Hugo 单页同样输出 `/专题/slug/index.html`），
  封面都按同名放 `assets/covers/`，所以切换形式不会改变线上地址
- 新文章按此规则选形式；改已有文章（目录 ↔ 单文件）后必须重新构建核对 URL 未变

当前 47 篇 leaf / 142 篇散页（合计 189 篇，2026-12-01 实测），**全部符合本规则**：
每个 leaf 目录都带图，没有配图的文章都是散页。历史遗留情况已清理，不要新建无图目录。

### 封面 SVG

- 位置：`assets/covers/`，文件名与文章**同名**（`omp安装使用教程.md` → `omp安装使用教程.svg`）
- **例外——同一系列可共用一张封面**：专题内文章数量很多时（教程类，几十篇），
  允许全系列共用一张通用封面，`featureimage` 统一指向它
  （如 68 章的 `covers/typescript-tutorial.svg`），不必一章一张
- 规格：1500×1000 SVG，深色渐变底 + 顶部光晕，三色（背景、光晕、装饰线）取自同一色相，
  各专题独立配色；新增文章的色相要与同专题既有封面区分开
- 布局元素：编号标签（`SOFTWARE CONFIG · 10` 或 `{TOPIC} · NN`）、大标题（92px）、
  副标题（32px）、装饰线、卡片区（圆角矩形 + 序号 + 中英文标题）、底部说明 + `Wai Minutes` 水印
- 编号：本专题已有序号的文章按序号（`01`、`02`...）；参考性文档用描述性标题，序号延后
- **色标顺序是硬约束**：前三个 `stop-color` 必须是 `linearGradient id="bg"` 的三档
  （offset 0 / 0.58 / 1），第四个是 `radialGradient id="glow"` 的起始色。
  首页专题卡的色带按这个顺序取色（`layouts/shortcodes/feature.html`），
  顺序写反不会报错，只会让首页那张卡静默变成别的颜色
- 封面 SVG 一律手写或按此规范生成；只有 `scripts/make-icons.py` 产出的 favicon 系列是脚本生成

## 行尾与编码

全仓库统一 **UTF-8 无 BOM + LF**（行尾单字节 `0x0A`）：

- **新建文件一律 LF + 无 BOM**——`.md`、`.svg`、`.html`、`.css`、`.yaml`、`.h`、`.cpp` 等全部适用
- **编辑已有文件只改内容，保留它原来的行尾。** 本仓库 HEAD 里 CRLF 与 LF 是混用的
  （`assets/design-pattern/*.h|*.cpp` 与部分 content 文件为 CRLF，其余为 LF），
  顺手把整文件行尾换掉会让 `git diff` 变成整文件级、**无法审阅**
- **禁止 UTF-8 BOM**（`EF BB BF`）。HEAD 里 BOM 数为 0；BOM 会让 `grep`/`diff`/linter
  以为整文件被改过，Hugo 输出 HTML 时还得额外剥掉
- **例外**：Windows 原生 `.bat` / `.cmd` 必须用 CRLF（本仓库目前没有这两类文件）
- **例外**：`assets/design-pattern/` 与 `assets/datastructure/` 下部分 `.h` / `.cpp` 是 **GBK 编码**
  （含中文注释）。不要用 UTF-8 解码工具重写它们——会把内容写坏；
  需要改行尾时只做字节级替换（`0D 0A` → `0A`）
- 提交前自查：带 `--ignore-cr-at-eol` 与不带该参数的 `git diff --numstat` 数字应接近，
  差值就是纯行尾噪音（2026-09-28 对齐后实测差值 = 2）

## 构建

- **不要修改 `themes/blowfish/`。** 主题整目录提交进本仓库（vendored），改动会在升级主题时冲突。
  所有定制放 `layouts/`、`assets/`、`data/`，见下。
- 本地开着 `hugo server` 时，另开终端构建会**卡在构建锁上**（一直等、不报错）。
  一律用：
  ```bash
  hugo --noBuildLock
  ```
- 提交前**必须**构建通过，且输出**零警告**。
- CI（`.github/workflows/gh-pages.yml`）用 `hugo --minify` 构建；本地可照此预演。
- `themes/blowfish/.github/workflows/` 下有 7 个 workflow（build / greetings / stale /
  test / pages / create-config-zip / hugo-version-update），**永远不会运行**：GitHub 只加载
  仓库根的 `.github/workflows/`，而主题目录是 vendored 内容。它们不报错、不出现在
  Actions 列表里，属于正常现象——**不要去修、也不要删**（删了主题升级时会冲突）。
  本仓库真正的 CI 只有根目录那一个 `gh-pages.yml`。

## 站点定制的落点

| 想改什么 | 改哪里 |
| --- | --- |
| 首页专题卡 / 工具卡片 / 工具弹窗 | `layouts/shortcodes/` |
| 下载类链接行为 | `layouts/_default/_markup/render-link.html` |
| favicon、PWA manifest | `layouts/partials/favicons.html` |
| 首页注入脚本 | `layouts/partials/extend-head-uncached.html` |
| 任何样式 | `assets/css/custom.css`（主题的 Tailwind 是预编译提交的，站点新类只能写这里） |
| 工具清单 | `data/tools.yaml` |
| 站点图标 | 改 `scripts/make-icons.py` 后重跑，**不要手改 `static/` 下的 PNG** |

这些文件都是从主题原版复制后修改的，**主题升级时需跟着同步**——`scripts/update-theme.ps1`
的自检清单会逐项提醒。

- **`content/articles.md` 页头的统计句 `共 N 篇文章 · M 个专题` 是手写的**：
  **每增删一篇文章或一个专题，必须同步改这里的数字**（N = 全站文章总数，
  **不含 `content/articles.md` 这一页自己**——它是总目录页，Hugo 会把它算作一个
  page，但口径上不计入文章数，所以 `hugo list all` 的 `kind=page` 比 N 多 1；
  M = 专题目录数，不含 `tags/`）。该页日期/字数/阅读时长的关闭开关也在这个文件的
  frontmatter（`showdate` / `showwordcount` / `showreadingtime`，小写）。
- **`README.md` 里的同一批数字是第二处**：目录树注释的文章数、专题文章数表、合计句，
  与 `content/articles.md` 一起改，改完对一遍两处是否一致。
  首页专题卡上的数字是 Hugo 构建时实数出来的，**不用手改**（见 `layouts/shortcodes/feature.html`）。

## 工具与附件

- 工具本体放 `static/tools/<name>/`。**`static/` 下所有文件都会原样发布**，
  所以只放 `index.html` 与它的 `VERSION`，不要放 README、`.bat`、`.gitignore`。
- 加新工具：放文件 → 放图标到 `assets/icons/` → 在 `data/tools.yaml` 追加一条。
  清单里统一写相对路径（`tools/<name>/`）；带不带前导斜杠在根域下结果相同，
  不必再为子路径绕。

## 脚本

| 脚本 | 用途 |
| --- | --- |
| `scripts/make-icons.py` | 生成站点图标（需 Python + Pillow） |
| `scripts/update-theme.ps1` | 更新 vendored 主题（先预览，`-Apply` 才替换） |
| `scripts/ensure-proxy.ps1` | push 前检查代理：端口不通就拉起 `dev-sidecar`，并穿过代理发真实请求判定可用（退出码 0/1/2） |

## 用户决策要求

所有修复需用户确认后实施。**不得擅自执行任何修改**，直到用户明确指令。

## 不要提交

- `public/`、`resources/_gen/`、`.hugo_build.lock`、`.superpowers/` —— 本仓库 `.gitignore` 已覆盖
- `.claude/settings.local.json` —— 靠**全局** gitignore（`~/.config/git/ignore`）忽略，
  不是本仓库的规则。所以别把 `.claude/` 下的东西加进来，也别在 `.gitignore` 里重复加规则
- 未经用户明确指示，**不要执行 `git commit` / `git push`**：改动做完后停在工作区，由用户决定
