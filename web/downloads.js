(() => {
  const endpoint = "https://api.github.com/repos/ByteCompilier/ByteC/releases?per_page=100";
  const list = document.querySelector("#release-list");
  const latestBox = document.querySelector("#latest-release");
  const count = document.querySelector("#release-count");
  const search = document.querySelector("#release-search");
  const filters = [...document.querySelectorAll(".release-filter")];
  let releases = [];
  let activeFilter = "all";
  let query = "";

  const escapeText = (value) => String(value ?? "").replace(/[&<>"']/g, char => ({ "&":"&amp;", "<":"&lt;", ">":"&gt;", '"':"&quot;", "'":"&#39;" }[char]));
  const safeUrl = (value) => {
    try {
      const url = new URL(value);
      return url.protocol === "https:" && url.hostname === "github.com" ? escapeText(url.href) : "https://github.com/ByteCompilier/ByteC/releases";
    } catch {
      return "https://github.com/ByteCompilier/ByteC/releases";
    }
  };
  const formatDate = (value) => {
    if (!value) return "Date unavailable";
    return new Intl.DateTimeFormat(undefined, {year:"numeric",month:"short",day:"numeric",timeZone:"UTC"}).format(new Date(value));
  };
  const formatSize = (bytes) => {
    if (!Number.isFinite(bytes)) return "";
    return bytes >= 1048576 ? (bytes / 1048576).toFixed(2) + " MB" : Math.max(1,Math.round(bytes / 1024)) + " KB";
  };
  const stage = (release) => {
    const tag = (release.tag_name || "").toLowerCase();
    if (release.draft) return "draft";
    if (/^(rc|release[-_]?candidate)/.test(tag) || /\brc\s*\d*/i.test(release.name || "")) return "rc";
    if (/^beta/.test(tag) || /\bbeta\b/i.test(release.name || "")) return "beta";
    if (/^alpha/.test(tag) || /^alpha\b/i.test(release.name || "")) return "alpha";
    return "stable";
  };
  const stageLabel = (kind) => ({stable:"Stable",rc:"Release candidate",beta:"Beta",alpha:"Alpha",draft:"Draft"}[kind] || "Release");
  const badge = (kind, label) => '<span class="release-badge ' + kind + '">' + label + '</span>';
  const plainDescription = (body) => String(body ?? "").replace(/^#+\s*/gm,"").replace(/\*\*/g,"").replace(/\`/g,"").replace(/^\s*[-*]\s*/gm,"• ").trim();
  const assetLinks = (release, compact = false) => {
    const assets = release.assets || [];
    const links = assets.map(asset => {
      const name = escapeText(asset.name);
      const size = formatSize(asset.size);
      return '<a class="download-link' + (compact ? ' secondary' : '') + '" href="' + safeUrl(asset.browser_download_url) + '" target="_blank" rel="noreferrer" download>' + name + (size ? ' <small>' + size + '</small>' : '') + '</a>';
    });
    if (!assets.length) links.push('<a class="download-link secondary" href="' + safeUrl(release.html_url) + '" target="_blank" rel="noreferrer">Open release assets ↗</a>');
    return links.join("");
  };
  const renderLatest = (release) => {
    const kind = stage(release);
    const description = plainDescription(release.body).slice(0,520) || "Explore the release page for details and downloadable files.";
    latestBox.innerHTML =
      '<div class="summary-top"><span class="summary-version">ByteC ' + escapeText(release.tag_name) + '</span><span class="summary-badges">' +
      badge("latest","Latest release") + badge(kind,stageLabel(kind)) +
      '</span></div><p class="summary-description"></p><div class="summary-meta"><span>Published ' + formatDate(release.published_at) + '</span><span>' + (release.assets || []).length + ' downloadable assets</span></div><div class="summary-actions">' +
      assetLinks(release) + '<a class="download-link secondary" href="' + safeUrl(release.html_url) + '" target="_blank" rel="noreferrer">Release notes ↗</a></div>';
    latestBox.querySelector(".summary-description").textContent = description;
  };
  const render = () => {
    const filtered = releases.filter(release => {
      const kind = stage(release);
      const matchesFilter = activeFilter === "all" || (activeFilter === "archived" ? release.id !== releases[0].id : kind === activeFilter);
      const haystack = [release.tag_name,release.name,release.body].join(" ").toLowerCase();
      return matchesFilter && haystack.includes(query);
    });
    if (!filtered.length) {
      list.innerHTML = '<div class="release-empty">No releases match this search.</div>';
      return;
    }
    list.innerHTML = filtered.map(release => {
      const kind = stage(release);
      const isLatest = release.id === releases[0].id;
      const description = plainDescription(release.body).slice(0,420) || "No release notes were provided for this version. Open the original GitHub release for details.";
      const assetCount = (release.assets || []).length;
      return '<article class="release-card"><div class="release-date">' + formatDate(release.published_at) + '</div><div class="release-main"><div class="release-card-head"><h3>ByteC ' + escapeText(release.tag_name) + '</h3><div class="release-badges">' +
        (isLatest ? badge("latest","Latest") : badge("archived","Archived")) + badge(kind,stageLabel(kind)) +
        '</div></div><p class="release-description"></p><div class="release-card-actions"><a href="' + safeUrl(release.html_url) + '" target="_blank" rel="noreferrer">Release notes ↗</a><span class="asset-count">' + assetCount + ' asset' + (assetCount === 1 ? "" : "s") + '</span>' +
        '</div><div class="release-card-assets">' + assetLinks(release,true) + '</div></div></article>';
    }).join("");
    [...list.querySelectorAll(".release-card")].forEach((card,index) => {
      card.querySelector(".release-description").textContent = plainDescription(filtered[index].body).slice(0,420) || "No release notes were provided for this version. Open the original GitHub release for details.";
    });
  };
  filters.forEach(button => button.addEventListener("click", () => {
    activeFilter = button.dataset.filter || "all";
    filters.forEach(item => {
      const selected = item === button;
      item.classList.toggle("active",selected);
      item.setAttribute("aria-pressed",String(selected));
    });
    render();
  }));
  if (search) search.addEventListener("input", () => {
    query = search.value.toLowerCase().trim();
    render();
  });

  fetch(endpoint, {headers:{Accept:"application/vnd.github+json"}})
    .then(response => {
      if (!response.ok) throw new Error("GitHub returned HTTP " + response.status);
      return response.json();
    })
    .then(data => {
      releases = data.filter(item => !item.draft).sort((a,b) => new Date(b.published_at || b.created_at) - new Date(a.published_at || a.created_at));
      if (!releases.length) throw new Error("No published releases were found.");
      count.textContent = String(releases.length);
      renderLatest(releases[0]);
      render();
    })
    .catch(error => {
      latestBox.innerHTML = '<p class="release-error">Could not load release information automatically. You can still browse the official release archive.</p><a class="download-link" href="https://github.com/ByteCompilier/ByteC/releases" target="_blank" rel="noreferrer">Open GitHub Releases ↗</a>';
      list.innerHTML = '<div class="release-error">GitHub release history is temporarily unavailable (' + escapeText(error.message) + '). <a href="https://github.com/ByteCompilier/ByteC/releases" target="_blank" rel="noreferrer">View it on GitHub ↗</a></div>';
    });
})();