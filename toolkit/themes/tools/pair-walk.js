






const XHTML_NS = "http://www.w3.org/1999/xhtml";
const SVG_NS = "http://www.w3.org/2000/svg";
const SIDES = ["top", "right", "bottom", "left"];




const PAIRS = {
  Canvas: {
    text: ["CanvasText", "LinkText", "VisitedText", "ActiveText", "GrayText"],
    border: ["CanvasText", "ButtonBorder", "GrayText"],
  },
  Field: {
    text: ["FieldText", "GrayText"],
    border: ["FieldText", "ButtonBorder", "GrayText"],
  },
  ButtonFace: {
    text: ["ButtonText", "GrayText"],
    border: ["ButtonText", "ButtonBorder", "GrayText"],
  },
  SelectedItem: { text: ["SelectedItemText"], border: ["SelectedItemText"] },
  Highlight: { text: ["HighlightText"], border: ["HighlightText"] },
  AccentColor: { text: ["AccentColorText"], border: ["AccentColorText"] },
  Mark: { text: ["MarkText"], border: ["MarkText"] },
  
  SelectedItemText: { text: ["SelectedItem"], border: ["SelectedItem"] },
  ButtonText: { text: ["ButtonFace"], border: ["ButtonFace"] },
};

const FOREGROUNDS = [
  ...new Set(
    Object.values(PAIRS).flatMap(({ text, border }) => [...text, ...border])
  ),
];

const SYSTEM_COLORS = new Set(
  Object.entries(PAIRS).flatMap(([bg, p]) => [bg, ...p.text, ...p.border])
);























function frames(win) {
  return new Promise(r =>
    win.requestAnimationFrame(() => win.requestAnimationFrame(r))
  );
}





function parseRgb(v) {
  const m = v.match(
    /^rgba?\(([\d.]+),\s*([\d.]+),\s*([\d.]+)(?:,\s*([\d.]+))?\)$/
  );
  return (
    m && {
      rgb: [+m[1], +m[2], +m[3]].map(Math.round).join(","),
      a: m[4] === undefined ? 1 : +m[4],
    }
  );
}






function parseColor(ctx, v) {
  let m = parseRgb(v);
  if (m) {
    return m;
  }
  m = v.match(
    /^color\(srgb ([\d.e-]+) ([\d.e-]+) ([\d.e-]+)(?: \/ ([\d.]+))?\)$/
  );
  if (m) {
    return {
      rgb: [m[1], m[2], m[3]].map(x => Math.round(x * 255)).join(","),
      a: m[4] === undefined ? 1 : +m[4],
    };
  }
  
  if (!ctx.win.CSS.supports("color", v)) {
    return null;
  }
  ctx.canvas.fillStyle = v;
  const s = ctx.canvas.fillStyle;
  m = s.match(/^#(..)(..)(..)$/);
  return m
    ? {
        rgb: m
          .slice(1)
          .map(x => parseInt(x, 16))
          .join(","),
        a: 1,
      }
    : parseRgb(s);
}








function sysColors(ctx, anchor) {
  const probe = anchor.ownerDocument.createElementNS(XHTML_NS, "span");
  (anchor.shadowRoot || anchor).append(probe);
  const out = {};
  for (const n of SYSTEM_COLORS) {
    probe.style.color = n;
    out[n] = parseColor(ctx, ctx.win.getComputedStyle(probe).color)?.rgb;
  }
  probe.remove();
  return out;
}

function keywordsFor(ctx, rgb) {
  return Object.keys(PAIRS).filter(k => ctx.sys[k] == rgb);
}








function allowedKind(ctx, kind, surface) {
  const kws = keywordsFor(ctx, surface.rgb);
  const names = [...new Set(kws.flatMap(k => PAIRS[k][kind]))];
  return { kws, names, rgbs: new Set(names.map(n => ctx.sys[n])) };
}

function describe(el) {
  let s = el.localName;
  if (el.id) {
    s += "#" + el.id;
  }
  if (typeof el.className == "string" && el.className.trim()) {
    s += "." + el.className.trim().split(/\s+/).join(".");
  }
  return s;
}

function within(n, root) {
  for (; n; n = parentOf(n)) {
    if (n == root) {
      return true;
    }
  }
  return false;
}

function childrenOf(n) {
  if (n.shadowRoot) {
    return [...n.shadowRoot.children];
  }
  if (n.localName == "slot" && n.assignedElements().length) {
    return n.assignedElements();
  }
  return [...n.children];
}






function queryAll(win, sel) {
  return sel
    .split(">>>")
    .map(x => x.trim())
    .reduce(
      (roots, part) =>
        roots.flatMap(r => [...(r.shadowRoot || r).querySelectorAll(part)]),
      [win.document]
    );
}







function paintedBackground(ctx, el) {
  const value = ctx.win.getComputedStyle(el).backgroundColor;
  const p = parseColor(ctx, value);
  return p && p.a > 0 ? { el, value, ...p } : null;
}







function surfaceOf(ctx, el) {
  const { surfaces, surfaceEl, subject } = ctx;
  for (let c = null, n = el; n && n.nodeType == 1; c = n, n = parentOf(n)) {
    for (const s of c ? childrenOf(n) : []) {
      if (s != c && surfaces.has(s)) {
        const bg = paintedBackground(ctx, s);
        if (bg) {
          return bg;
        }
      }
    }
    if (surfaceEl && n == parentOf(subject)) {
      const bg = paintedBackground(ctx, surfaceEl);
      if (bg) {
        return bg;
      }
    }
    const bg = paintedBackground(ctx, n);
    if (bg) {
      return bg;
    }
  }
  
  const root = el.ownerDocument.documentElement;
  if (!ctx.canvasRgb.has(root)) {
    ctx.canvasRgb.set(root, sysColors(ctx, root).Canvas);
  }
  return {
    el: root,
    canvas: true,
    value: "Canvas",
    rgb: ctx.canvasRgb.get(root),
    a: 1,
  };
}

function nameOf(surface) {
  return surface.canvas ? "(canvas)" : describe(surface.el);
}








function authoredBorders(win, el) {
  const attr = el.getAttribute("style");
  el.style.setProperty("forced-color-adjust", "none", "important");
  const cs = win.getComputedStyle(el),
    out = {};
  for (const side of SIDES) {
    out[side] = cs.getPropertyValue(`border-${side}-color`);
  }
  if (attr === null) {
    el.removeAttribute("style");
  } else {
    el.setAttribute("style", attr);
  }
  return out;
}

function isDisabled(el) {
  for (let a = el; a; a = parentOf(a)) {
    if (
      a.nodeType == Node.ELEMENT_NODE &&
      (a.hasAttribute("disabled") || a.getAttribute("aria-disabled") == "true")
    ) {
      return true;
    }
  }
  return false;
}

function* walk(el) {
  yield el;
  for (const c of childrenOf(el)) {
    yield* walk(c);
  }
}
















function foregroundsOf(ctx, el) {
  const cs = ctx.win.getComputedStyle(el);
  const checks = [];
  const borderSides = SIDES.filter(
    side =>
      parseFloat(cs.getPropertyValue(`border-${side}-width`)) > 0 &&
      !["none", "hidden"].includes(cs.getPropertyValue(`border-${side}-style`))
  );
  const authored =
    ctx.forcedColorsActive && borderSides.length
      ? authoredBorders(ctx.win, el)
      : null;
  const text = textOf(el, cs);
  if (text) {
    checks.push({
      prop: "-webkit-text-fill-color",
      value: text.color,
      kind: "text",
    });
  }
  const svg = el.namespaceURI == SVG_NS;
  
  
  const image =
    el.localName == "img" ||
    el.localName == "image" ||
    cs.backgroundImage != "none";
  const fill = parseColor(ctx, cs.fill);
  
  const initialFill = fill?.rgb == "0,0,0" && !ctx.blackIsSystem;
  if ((svg || image) && fill && !initialFill) {
    checks.push({ prop: "fill", value: cs.fill, kind: "text" });
  }
  if (svg && parseColor(ctx, cs.stroke)) {
    checks.push({ prop: "stroke", value: cs.stroke, kind: "text" });
  }
  for (const side of borderSides) {
    checks.push({
      prop: `border-${side}-color`,
      value: cs.getPropertyValue(`border-${side}-color`),
      kind: "border",
      authored: authored && authored[side],
    });
  }
  if (cs.outlineStyle != "none" && parseFloat(cs.outlineWidth) > 0) {
    checks.push({
      prop: "outline-color",
      value: cs.outlineColor,
      kind: "border",
    });
  }
  return checks;
}











function judgeForeground(ctx, entry, el, surface, foreground, halfPair) {
  const { prop, value, kind, authored } = foreground;
  const p = parseColor(ctx, value);
  if (!p || p.a == 0) {
    return;
  }
  entry.checked++;
  if (halfPair) {
    const equals = FOREGROUNDS.filter(n => ctx.sys[n] == p.rgb);
    if (p.a == 1 && equals.length) {
      entry.findings.push({
        element: describe(el),
        prop,
        value,
        equals,
        problem:
          "a system foreground on a background that is not a system color",
        surface: nameOf(surface),
        surfaceValue: surface.value,
        surfaceKeywords: [],
      });
    }
    return;
  }
  if (kind == "border" && p.a == 1 && p.rgb == surface.rgb) {
    entry.invisibleBorders.push({
      element: describe(el),
      prop,
      value,
      surface: nameOf(surface),
    });
    return;
  }
  const allowed = allowedKind(ctx, kind, surface);
  if (p.a == 1 && allowed.rgbs.has(p.rgb)) {
    return;
  }
  
  if (
    !ctx.forcedColors &&
    p.a < 1 &&
    allowed.rgbs.has(p.rgb) &&
    isDisabled(el)
  ) {
    return;
  }
  
  if (
    !ctx.forcedColors &&
    p.a == 1 &&
    ((p.rgb == ctx.sys.AccentColor && p.rgb != surface.rgb) ||
      !Object.values(ctx.sys).includes(p.rgb))
  ) {
    return;
  }
  const was = authored && parseColor(ctx, authored);
  const spacer = kind == "border" && was && was.a == 0;
  entry.findings.push({
    element: describe(el),
    prop,
    value,
    ...(spacer && {
      authored,
      problem:
        "transparent as authored, painted under forced colors (a spacer border reverts to the element color)",
    }),
    equals: Object.keys(ctx.sys).filter(n => ctx.sys[n] == p.rgb && p.a == 1),
    surface: nameOf(surface),
    surfaceKeywords: allowed.kws,
    allowed: allowed.names,
  });
}









function checkElement(ctx, entry, el, skipped) {
  const surface = surfaceOf(ctx, el);
  
  const surfaceIsSystem = !!keywordsFor(ctx, surface.rgb).length;
  const halfPair = surface.a == 1 && !surfaceIsSystem && ctx.forcedColors;
  if (!halfPair && (surface.a < 1 || !surfaceIsSystem)) {
    if (!skipped.has(surface.el)) {
      skipped.add(surface.el);
      entry.notJudged.push({
        surface: nameOf(surface),
        value: surface.value,
        reason: surface.a < 1 ? "translucent" : "not a system color",
      });
    }
    return;
  }
  for (const foreground of foregroundsOf(ctx, el)) {
    judgeForeground(ctx, entry, el, surface, foreground, halfPair);
  }
}








function standInSurface(surfaces, subject) {
  const outside = [...surfaces].filter(s => !within(s, subject));
  for (let a = parentOf(subject); a; a = parentOf(a)) {
    const beside = outside.find(s => parentOf(s) == a);
    if (beside) {
      return beside;
    }
  }
  return outside[0] || null;
}







async function walkState(ctx, state) {
  const { subject } = ctx;
  const entry = {
    subject: describe(subject),
    state,
    surface: null,
    findings: [],
    notJudged: [],
    invisibleBorders: [],
    checked: 0,
  };
  let clearLocks = () => {};
  if (state != "default") {
    if (typeof InspectorUtils == "undefined") {
      entry.error = "pseudo-class locks need the chrome context";
      return entry;
    }
    const lock = lockState(subject, state);
    clearLocks = lock.clear;
    if (lock.notLocked.length) {
      entry.error = lock.notLocked
        .map(pc => `${pc} is not a pseudo-class InspectorUtils can lock`)
        .join("; ");
      clearLocks();
      return entry;
    }
  }
  finishTransitions(subject.ownerDocument);
  await frames(ctx.win);
  try {
    const own = surfaceOf(ctx, subject);
    entry.surface = {
      element: nameOf(own),
      value: own.value,
      keywords: own.a == 1 ? keywordsFor(ctx, own.rgb) : [],
    };
    const skipped = new Set();
    for (const el of walk(subject)) {
      if (isVisible(el)) {
        checkElement(ctx, entry, el, skipped);
      }
    }
  } finally {
    clearLocks();
  }
  if (!entry.checked) {
    entry.warning =
      "checked nothing: no foreground sat on a surface that equals a system color";
  }
  return entry;
}










async function pairWalk(win, { selectors, states, surfaceSelector }) {
  const mq = q => win.matchMedia(q).matches;
  const out = {
    regime: {
      forcedColors: mq("(forced-colors)"),
      forcedColorsActive: mq("(forced-colors: active)"),
      prefersContrast: mq("(prefers-contrast)"),
      dark: mq("(prefers-color-scheme: dark)"),
    },
    subjects: [],
  };
  
  const ctx = {
    win,
    canvas: win.document.createElementNS(XHTML_NS, "canvas").getContext("2d"),
    canvasRgb: new Map(),
    surfaces: new Set(),
    surfaceEl: null,
    subject: null,
    sys: null,
    blackIsSystem: false,
    forcedColors: out.regime.forcedColors,
    forcedColorsActive: out.regime.forcedColorsActive,
  };
  if (!out.regime.prefersContrast && !out.regime.forcedColors) {
    out.warning =
      "neither prefers-contrast nor forced colors: only a background authored as a system color can be judged";
  }
  const subjects = selectors
    ? selectors.flatMap(sel => queryAll(win, sel))
    : globalThis.pairWalkSubjects || [];
  if (!subjects.length) {
    out.error =
      "no subject: " +
      (selectors
        ? selectors.join(", ")
        : "globalThis.pairWalkSubjects is empty");
  }
  if (surfaceSelector) {
    ctx.surfaces = new Set(queryAll(win, surfaceSelector));
    if (!ctx.surfaces.size) {
      out.error = "no surface: " + surfaceSelector;
    }
  }
  const restoreRemoteControl = liftRemoteControl(
    subjects.map(s => s.ownerDocument.documentElement)
  );
  try {
    for (const subject of out.error ? [] : subjects) {
      ctx.subject = subject;
      ctx.surfaceEl = standInSurface(ctx.surfaces, subject);
      ctx.sys = sysColors(ctx, subject);
      ctx.blackIsSystem = Object.values(ctx.sys).includes("0,0,0");
      for (const state of states) {
        out.subjects.push(await walkState(ctx, state));
      }
    }
  } finally {
    restoreRemoteControl();
  }
  return out;
}
