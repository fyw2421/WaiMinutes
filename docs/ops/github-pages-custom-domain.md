# Hugo 博客接入自定义域名全流程（GitHub Pages + DigitalPlat 免费域）

以本站（`fyw2421.github.io/WaiMinutes/` → `waiminutes.dpdns.org`）的实操为例，
把「换域名」这件事拆成六步，附三个真实踩过的坑、验收命令和症状对照表。

> 一句话结论：**域名绑定、证书签发全都绿了还 404，八成是少了一次「手动重跑部署」**——
> GitHub 只把构建产物挂到「自定义域保存之后」跑的那次部署的 Host 上。

---

## 一、速查：六步顺序

| # | 在哪做 | 做什么 | 做完的标志 |
| --- | --- | --- | --- |
| 1 | 仓库 | `baseURL` 换新域（去掉项目站子路径）、`static/CNAME` 写新域名 | 构建产物里有 `CNAME`，canonical 是新域 |
| 2 | 域名商控制台（本文为 DigitalPlat One） | 注册时委派模式选内置 DNS；根域 4 条 A 记录 + `www` 一条 CNAME（**值带尾点**） | `Resolve-DnsName -Server 8.8.8.8` 四个 IP 全回，www 解析到 `<用户名>.github.io` |
| 3 | GitHub Pages 设置 | Custom domain 填新域并 Save | `DNS check successful`，证书 3/3 激活 |
| 4 | GitHub Actions | **手动重跑一次部署**（Run workflow → `main`） | `https://<新域>/` 从 404 变 200 |
| 5 | GitHub Pages 设置 | 勾上 Enforce HTTPS | `http://` 变 301 到 `https://` |
| 6 | 仓库（可选） | `enableRobotsTXT = true` 生成 `robots.txt` | `/robots.txt` 200 且含 sitemap 行 |

第 4 步是开关式动作，**不能省**；其余五步都是配置，做漏了症状各不相同（见第九节）。

---

## 二、前置条件

- 一个仓库 + GitHub Pages 已开启，部署方式二选一：
  - **GitHub Actions** 部署（本站用的这种，`.github/workflows/gh-pages.yml` 里 `actions/deploy-pages`）；
  - 或「Deploy from a branch」（直接推 `gh-pages` 分支）。
  两种方式都要保证 **CNAME 进构建产物**（见第三节），否则每次部署会把域名冲掉。
- 一个域名，且能改 DNS。本文用 DigitalPlat 的免费子域 `*.dpdns.org`
  （`dashboard.digitalplat.org`），换 Cloudflare、阿里云国际、Namecheap 同样适用，只是面板文案不同。
- 站点是**纯静态**（Hugo 构建产物）。GitHub Pages 不跑后端，也不需要 `index.html` 之外的东西。

---

## 三、第 1 步：仓库侧改造

### (一) `baseURL` 去掉项目站子路径

项目站（`<用户名>.github.io/<仓库名>/`）的地址带一段子路径，`baseURL` 里也写着它：

```toml
# 迁移前（项目站）
baseURL = 'https://fyw2421.github.io/WaiMinutes/'

# 迁移后（自定义域，注意末尾斜杠保留）
baseURL = 'https://waiminutes.dpdns.org/'
```

**子路径必须去掉**，否则全站 `href`、`src`、sitemap、RSS 里都会拖着一截 `/WaiMinutes/`，
新域名下访问就是成片的 404。

同时扫一遍正文里**手写死的站内链接**：迁移前这些链接长这样
`[某某](/WaiMinutes/design-pattern/designpattern01-principles-types/)`，
`baseURL` 改了不会自动帮它们去前缀，需要逐条改成根相对（`/design-pattern/...`）。
本站这次一共修了 24 条。

### (二) `static/CNAME`：域名要能活过下一次部署

Actions 部署时，产物就是 `public/` 目录，域名信息得**作为文件一起发出去**：

```text
static/CNAME          ← 文件名就叫 CNAME，无扩展名
内容一行：waiminutes.dpdns.org
```

编码按仓库约定：UTF-8 **无 BOM** + **LF**（末尾一个 `0a`）。
漏了它，第一次手动部署域名还在、下一次 push 自动部署后域名就消失了——
这也是「明明昨天还好好的」最常见的解释。

### (三) `enableRobotsTXT`：否则 `/robots.txt` 一直 404

Hugo 默认**不输出** `robots.txt`。Blowfish 主题里已经备好模板
（`themes/blowfish/layouts/robots.txt`：生产构建 `Allow: /`，末尾
`Sitemap: {{ "sitemap.xml" | absURL }}`，绝对地址自动跟随 `baseURL`），
只差一个开关：

```toml
enableRobotsTXT = true
```

生成结果：

```text
User-agent: *
Allow: /
Sitemap: https://waiminutes.dpdns.org/sitemap.xml
```

### (四) 本地验收

```bash
hugo --noBuildLock 2>&1 | grep -iE "error|warn"    # 必须无输出
cat public/CNAME                                   # 应只有一行新域名
grep -o 'rel=canonical href=[^ >]*' public/index.html   # 应是 https://<新域>/
grep -rn 'href="/<仓库名>/' public/index.html      # 应无结果
```

本地构建一律带 `--noBuildLock`：开着 `hugo server` 时另开终端构建会卡在构建锁上（只等不报错）。

---

## 四、第 2 步：DNS 配置（根域 A + www CNAME）

GitHub Pages 官方要求的记录就这些（TTL 300 即可）：

| 主机记录 | 类型 | 值 |
| --- | --- | --- |
| `@`（根域） | A | `185.199.108.153` |
| `@`（根域） | A | `185.199.109.153` |
| `@`（根域） | A | `185.199.110.153` |
| `@`（根域） | A | `185.199.111.153` |
| `www` | CNAME | `<用户名>.github.io.` |

四条 A 是官方推荐写法（GitHub 有四个边缘 IP，少填几个也能用，但冗余就没了）。

### (一) 注册域名时，委派模式选哪个

在 `dashboard.digitalplat.org` 注册（本文用的是免费子域 `waiminutes.dpdns.org`），
注册弹窗里"委派模式"三选一：

| 选项 | 含义 | 什么时候选 |
| --- | --- | --- |
| **DigitalPlat DNS（推荐）** | 域名托管在他们的权威 DNS，记录直接在 dashboard 里加 | **本文这种场景就选这个**，最省事 |
| 外部名称服务器 | 把 NS 指到 Cloudflare / 阿里云 DNS 等别家 | 已有现成 DNS 平台、想统一管理多处域名 |
| 稍后配置 | 先只占住域名，NS 之后再改 | 只想先把名字留住，DNS 回头再说 |

选第一个，注册完成后直接进
`https://dashboard.digitalplat.org/domains/<你的域>?tab=dns-records`。
系统会自动建两条 NS（`dns1.digitalplat.org` / `dns2.digitalplat.org`），**不用动它们**；
想中途换托管方，面板右上角有「使用其他名称服务器」。

### (二) 在面板里加 4 条 A 记录

以主域 `waiminutes.dpdns.org` 为例，**同一步骤重复 4 次**：

1. 点「添加记录」（右上角）；
2. 类型下拉选 **A**；
3. 名称填 `@` —— 在这个免费子域里 `@` 就等于 zone 根 `waiminutes.dpdns.org`；
4. 值框**只填一个 IP**：`185.199.108.153`；
5. TTL 填 `300`；
6. 保存，回列表，回到第 1 步换下一个 IP（`.109.153` / `.110.153` / `.111.153`）。

错误的写法：把四个 IP 换行粘进同一个值框 → 报
`Record values cannot contain control characters`（换行符被当成值的一部分了）。

> 为什么根域不能一条搞定？在这个面板里 `waiminutes.dpdns.org` 本身就是 zone 根，
> 而根域只允许 A/AAAA，不允许 CNAME——所以只能老老实实填 4 条 A。
> `www` 才是它下面的子域，可以用 CNAME。

### (三) 在面板里加 www 的 CNAME

1. 「添加记录」→ 类型选 **CNAME**；
2. 名称填 `www`（不要写成 `www.waiminutes.dpdns.org`，前缀就够）；
3. 值写 `fyw2421.github.io.` —— **末尾那个点必须有**；
4. TTL `300` → 保存。

漏掉尾点的后果：面板把它当**相对名**，自动拼上 zone，实际值变成
`fyw2421.github.io.waiminutes.dpdns.org.` —— 解析结果错，GitHub Pages 那边会一直挂着
`www.waiminutes.dpdns.org is improperly configured (InvalidDNSError)` 的黄条。

存错了不用删记录：点该行右侧编辑，把值改成带尾点的版本保存即可（实测这一改就对了）。

### (四) 面板自检与真正的验证

- 面板上有「检查 DNS」「刷新」按钮；记录计数会显示「已用 5 / 200 条」（4 条 A + 1 条 www）。
- 「导出区域文件」可以核对最终 zone 内容，适合怀疑"面板到底存没存进去"时用。
- **面板自检通过 ≠ 解析已生效**，而且本机 DNS 有缓存（尤其是改 DNS 前查过几次的话，
  会缓存一段时间的"解析失败"）。直接问公共 DNS：

```powershell
Resolve-DnsName -Name waiminutes.dpdns.org -Type A -Server 1.1.1.1
Resolve-DnsName -Name www.waiminutes.dpdns.org -Type CNAME -Server 8.8.8.8
# 期望：4 个 185.199.x.153 全返回；www 的 NameHost = fyw2421.github.io（不带 zone 后缀）
```

### (五) 这一步的三个报错（速查）

| 报错 / 症状 | 原因 | 解决 |
| --- | --- | --- |
| `CNAME cannot be used at the domain root` | 根域不允许 CNAME（DNS 规范如此，面板提前拦住） | 根域只填那 4 条 A |
| `Record values cannot contain control characters` | 4 个 IP 换行贴在同一个值框里 | 一条记录一个值，建 4 条 |
| 解析成 `xxx.github.io.<你的域>.` | CNAME 值没写尾点，被当相对名拼上了 zone | 值写成 `<用户名>.github.io.`（带尾点） |

---

## 五、第 3 步：GitHub Pages 绑定自定义域

仓库 → Settings → Pages → **Custom domain** 填入新域 → Save。

- Save 变灰是正常的：值是 `waiminutes.dpdns.org` 且与已保存值相同，按钮就不可点。
- 下方状态会依次出现：`DNS Check in Progress` → `DNS check successful`。
- 再往下是证书区块，正常流程是 1/3 → 3/3：
  `Certificate Requested: Detected a change to DNS settings. Requesting a new certificate.`
  → `Certificate Active: ...`
  改 DNS 会触发**重签**，几分钟到十几分钟；期间旧证书继续服务，HTTPS 不会中断。
- `Enforce HTTPS` 的勾选框在证书签发完成前是**灰的、点不动**，别反复试。

此时不要以为结束了——域名已绑、证书可用、页面显示 "Your site is live at ..."，
`https://<新域>/` 仍可能是 GitHub 的 404。原因见下一步。

---

## 六、第 4 步：★ 手动重跑一次部署（本流程的核心）

**症状**：域名已保存、`DNS check successful`、证书 3/3，"Your site is live" 也显示了，
但 `https://<新域>/?cb=<随机>` 返回 404，响应头 `Server: GitHub.com`，正文是一张 404 图。

**根因**：GitHub 只在**自定义域保存之后**跑的那次部署里，才把构建产物关联到新的 Host。
保存域名之前跑的部署，即使 `completed successfully`，产物也只挂在旧地址（
`<用户名>.github.io/<仓库>/`）下。

**做法**：Actions → 左侧 `Deploy to GitHub Pages` → 右上 **Run workflow** →
分支选 `main` → Run。几十秒后（build 二十几秒 + deploy 十几秒）刷新站点，404 变 200。

```powershell
# 绕开本机缓存与代理，确认到底有没有在供页
curl.exe -sS -o NUL -w "%{http_code}`n" "https://waiminutes.dpdns.org/?cb=$([guid]::NewGuid())"
```

后续每次 push `main` 都会自动部署，**只有换域名 / 改 Pages 设置这一次需要手动触发**。

---

## 七、第 5 步：强制 HTTPS

证书 3/3 激活、`Enforce HTTPS` 勾选框从灰变可点之后，勾上它。
1～2 分钟后 `http://` 才开始 301 到 `https://`（边缘生效有延迟，别在这两分钟里判定失败）：

```powershell
curl.exe -sS -o NUL -w "%{http_code} %{redirect_url}`n" http://waiminutes.dpdns.org/
# 期望 301 https://waiminutes.dpdns.org/
```

`www` 也会一起被接管：`https://www.<新域>/` → 301 到 `https://<新域>/`
（前提是第 2 步的 CNAME 正确，证书才会覆盖 `www` 这个名字）。

---

## 八、第 6 步：验收清单

逐条打勾，任何一条不符就回对应步骤看：

| 检查项 | 命令 / 方法 | 期望 |
| --- | --- | --- |
| 首页 | `Invoke-WebRequest https://<新域>/ -NoProxy -SkipHttpErrorCheck` | 200，标题正确 |
| 内页 | 抽一篇带图的文章页、一个工具页 | 均 200 |
| 静态资源 | 首页里的 `/css/main.bundle.min.*.css` 直接访问 | 200，体积正常（不是 0 字节） |
| canonical | 首页 HTML 里的 `rel=canonical` | `https://<新域>/`，不是旧地址 |
| sitemap | `/sitemap.xml` | 200，首条 URL 是新域 |
| robots | `/robots.txt` | 200，`Sitemap:` 行为新域（需第 1 步开关） |
| www | `https://www.<新域>/` | 301 到主域，且**证书校验通过**（不带 `-k`） |
| HTTPS 强制 | `http://<新域>/` | 301 到 https |
| 旧链接残留 | `grep -c 'href="/<仓库名>/'` 构建产物 | 0 |

> 本机对 `www.<新域>` 报「不知道这样的主机」多半只是**负缓存**没到期（改 DNS 前查过一次就会缓存
> 一段时间）。用 `-Server 8.8.8.8` 核验真实解析，或直接 `curl --resolve www.<新域>:443:<IP>` 试。

---

## 九、症状对照表（排查用）

| 症状 | 最可能原因 | 处理 |
| --- | --- | --- |
| `https://<新域>/` 404，`Server: GitHub.com`，长度约 9115 | 域名保存**之后**没再部署过 | 手动 Run workflow（第六节） |
| 旧地址 `<用户名>.github.io/<仓库>/…` 返回 200，内容是**新域名那一版**但**没有跳转** | 自定义域还没完全生效（DNS/证书/部署三件未齐） | 按第六节手动跑一次部署；生效后旧地址会自动 301 到新域、路径保留 |
| 「Your site is live at ...」但页面 404 | 同上 | 同上 |
| 首页 200，图片/样式全丢 | `baseURL` 仍带子路径，或站内链接硬编码了 `/仓库名/` | 第三节 (一) |
| 域名过一两天自己没了 | 构建产物里没有 `CNAME` | 第三节 (二) |
| `/robots.txt` 404 | 没开 `enableRobotsTXT` | 第三节 (三) |
| Pages 页黄条 `www.<新域> is improperly configured (InvalidDNSError)` | `www` 的 CNAME 值没带尾点，被拼成了 `xxx.github.io.<zone>.` | 第四节 (三)：改成 `<用户名>.github.io.` |
| 根域 A 记录填成 CNAME / 面板报 `CNAME cannot be used at the domain root` | 根域只允许 A/AAAA | 第四节 (二)：4 条 A 记录，一条一个 IP |
| 报 `Record values cannot contain control characters` | 多个 IP 换行塞进同一个值框 | 第四节 (二)：拆成多条单值记录 |
| `www` 报证书错误（`SEC_E_WRONG_PRINCIPAL` / `WRONG_PRINCIPAL`） | 证书还没覆盖 www，或 CNAME 被拼成了 `xxx.<zone>.` | 看证书是否 3/3；核对 CNAME 尾点 |
| `www` 本机解析不到 | 本机负缓存 / 本地 DNS 未刷新 | `-Server 8.8.8.8` 核验，或等缓存过期 |
| `http://` 返回 200 不跳转 | Enforce HTTPS 没生效（勾选前证书未签发，或刚勾上未传播） | 等 1～2 分钟；必要时取消再勾一次 |
| 根域 A 记录填了 CNAME | 面板拒绝或记录失效 | 根域只能 A |

---

## 十、以后换域名 / 换域名商，要动哪几处

一份清单，避免漏改（漏哪一处，症状都在第九节里）：

1. `hugo.toml` 的 `baseURL`（自定义域不带子路径，末尾斜杠保留）；
2. `static/CNAME` 的文件内容；
3. `AGENTS.md` / `README.md` 等文档里写死的线上地址、本地预览地址；
4. 正文里手写死的站内绝对链接（有没有 `/仓库名/` 前缀）；
5. DNS：根域 4 条 A + `www` 一条 CNAME（值带尾点）；
6. GitHub Pages 的 Custom domain 字段 → 保存 → 等证书；
7. **Actions 手动重跑一次部署**；
8. 勾 Enforce HTTPS；
9. 验收（第八节）。

---

## 十一、已知边界与风险

- **旧地址会自动 301 到新域，但只在「完全生效」之后。** 自定义域跑通（DNS 校验通过 +
  证书激活 + 那次手动重跑完成）之后，`https://<用户名>.github.io/<仓库>/<路径>` 会 301 到
  `https://<新域>/<路径>`，**路径原样保留**——实测首页、文章页、工具页、`sitemap.xml`、
  `index.xml` 和 CSS 六条，`http` 与 `https` 两种入口都跳。
  注意时间差：**生效之前它返回 200**（内容已经是新域名那一版），所以「旧地址还 200」
  不等于迁移失败，只说明还没走完第六节。
- **那个 301 是 GitHub 代劳的，不是你能配的。** 一旦撤掉自定义域（或 Unpublish 旧站），
  它会自动消失、旧地址回到 200。想彻底只留一个入口，只能 Unpublish 站点或删仓库。
- **免费域要手动续期。** `dpdns.org` 这类免费子域通常按年续（到期前会发邮件），
  过期后域名会被回收、记录和证书一起失效。建议在日历里挂一条提前一个月的提醒。
- **命名空间可能整体迁移。** 免费域后缀（如 `dpdns.org`）历史上换过提供方，
  换的时候所有 A/CNAME 都要跟着改；这也是不建议把免费域当唯一入口的原因。
- **国内可达性不保证。** 免费域 + 境外 CDN 的组合在国内可能偶发解析污染或拦截，
  需要长期稳定访问时，建议另外备一个自有域名。
- **证书是 GitHub 代签的**，覆盖主域与 `www`；不要自己塞证书，Pages 不支持上传自定义证书。

---

## 十二、本文对应的一次实操记录（可对照）

| 时间点 | 动作 | 结果 |
| --- | --- | --- |
| 09:0x | 仓库改造 + 发布（`main` / tag `v1.1.12`） | CI 成功，旧地址内容已是新域名版本 |
| 09:1x | DNS：4 条 A + www CNAME（第一次写成相对名） | 主域解析正常，www 被拼成 `xxx.<zone>.` |
| 09:1x | 修正 CNAME 为带尾点 | 公共 DNS 核验通过 |
| 09:2x | Pages 填域名、DNS 绿、证书可用 | `https://<新域>/` **仍 404** |
| 09:30 | Actions 手动 Run workflow（`main`） | 数分钟后 **200**，站点上线 |
| 09:4x | 证书重签完成后勾 Enforce HTTPS | `http://` 转 301 |
| 09:5x | 自定义域完全生效 | 旧项目站地址开始 301 到新域（`…/WaiMinutes/android/android-notes/` → `…/android/android-notes/`，路径保留） |
