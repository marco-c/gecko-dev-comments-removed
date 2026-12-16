












function parentOf(n) {
  return n.assignedSlot || n.parentElement || n.getRootNode().host;
}












function lockState(subject, state) {
  const locked = new Set([subject]);
  InspectorUtils.clearPseudoClassLocks(subject);
  const pcs =
    state == "default"
      ? []
      : state
          .split(":")
          .filter(Boolean)
          .map(pc => ":" + pc);
  for (const pc of pcs) {
    const chain = [subject];
    if (pc == ":hover" || pc == ":active") {
      for (let a = parentOf(subject); a; a = parentOf(a)) {
        chain.push(a);
      }
    }
    for (const el of chain) {
      InspectorUtils.addPseudoClassLock(el, pc);
      locked.add(el);
    }
  }
  return {
    notLocked: pcs.filter(
      pc => !InspectorUtils.hasPseudoClassLock(subject, pc)
    ),
    clear: () => {
      for (const el of locked) {
        InspectorUtils.clearPseudoClassLocks(el);
      }
    },
  };
}








function finishTransitions(doc) {
  const scopes = [doc];
  for (let i = 0; i < scopes.length; i++) {
    for (const a of scopes[i].getAnimations()) {
      if (doc.defaultView.CSSTransition.isInstance(a)) {
        a.finish();
      }
    }
    for (const el of scopes[i].querySelectorAll("*")) {
      if (el.openOrClosedShadowRoot) {
        scopes.push(el.openOrClosedShadowRoot);
      }
    }
  }
}








function liftRemoteControl(roots) {
  const saved = new Map();
  for (const root of roots) {
    if (!saved.has(root)) {
      saved.set(root, root.getAttribute("remotecontrol"));
      root.removeAttribute("remotecontrol");
    }
  }
  return () => {
    for (const [root, value] of saved) {
      if (value !== null) {
        root.setAttribute("remotecontrol", value);
      }
    }
  };
}









function textOf(el, cs) {
  const NO_TEXT_INPUTS = [
    "checkbox",
    "radio",
    "range",
    "color",
    "image",
    "hidden",
  ];
  if (
    el.namespaceURI ==
      "http://www.mozilla.org/keymaster/gatekeeper/there.is.only.xul" &&
    el.matches(":is(label, description)[value]")
  ) {
    return {
      text: el.getAttribute("value"),
      
      
      color: el.ownerDocument.defaultView.getComputedStyle(el, "::before")
        .webkitTextFillColor,
    };
  }
  if (
    el.localName == "textarea" ||
    (el.localName == "input" && !NO_TEXT_INPUTS.includes(el.type))
  ) {
    return el.value ? { text: el.value, color: cs.webkitTextFillColor } : null;
  }
  const text = [...el.childNodes]
    .filter(n => n.nodeType == 3)
    .map(n => n.textContent)
    .join("")
    .trim();
  return text ? { text, color: cs.webkitTextFillColor } : null;
}
