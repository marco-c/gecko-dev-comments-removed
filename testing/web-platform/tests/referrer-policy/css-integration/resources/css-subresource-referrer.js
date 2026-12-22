


















function documentReferrerPolicyParam() {
  return new URLSearchParams(location.search).get('document-referrer-policy');
}

{
  const policy = documentReferrerPolicyParam();
  if (policy !== null && policy !== 'default') {
    const meta = document.createElement('meta');
    meta.name = 'referrer';
    meta.content = policy;
    document.head.appendChild(meta);
  }
}




function describeReferrer(referrer, referrer_source, stylesheet) {
  if (referrer === undefined) {
    return 'no referrer';
  }
  if (referrer === referrer_source) {
    return 'the full URL';
  }
  if (referrer === new URL(referrer_source).origin + '/') {
    return 'the origin';
  }
  if (stylesheet === 'external') {
    const document_url = location.href.split('#')[0];
    if (referrer === document_url) {
      return 'the document URL (instead of the style sheet URL)';
    }
    if (referrer === location.origin + '/') {
      return 'the document origin (instead of the style sheet origin)';
    }
  }
  return 'an unexpected referrer: ' + referrer;
}

function loadStyleSheet(href) {
  return new Promise((resolve, reject) => {
    const link = document.createElement('link');
    link.rel = 'stylesheet';
    link.href = href;
    link.onload = resolve;
    link.onerror = () => reject(new Error('Failed to load the style sheet'));
    document.head.appendChild(link);
  });
}




function testCssSubresourceReferrer({
  
  
  
  
  stylesheet,

  
  
  
  
  stylesheet_referrer_policy,

  
  
  
  subresource,

  
  svg_property = 'filter',

  
  
  
  
  
  
  
  
  
  
  
  
  
  
  target,

  
  modifiers = '',

  
  
  expected,
}) {
  const stylesheet_description = {
    'external': stylesheet_referrer_policy === undefined ?
        'an external style sheet without a Referrer-Policy header' :
        `an external style sheet with Referrer-Policy: ${
            stylesheet_referrer_policy}`,
    'inline': 'a <style> element',
    'style-attribute': 'a style attribute',
  }[stylesheet];
  const document_policy_param = documentReferrerPolicyParam();
  const document_policy_description =
      document_policy_param === null || document_policy_param === 'default' ?
      'the default' :
      document_policy_param;
  const description = [
    `${target} ${subresource === 'svg' ? `SVG ${svg_property}` : subresource}`,
    `in ${stylesheet_description}`,
    modifiers ? `with ${modifiers}` : 'without modifiers',
    `in a document with ${document_policy_description}`,
    `referrer policy sends ${expected}`,
  ].join(' ');

  promise_test(async t => {
    
    if (document.readyState === 'loading') {
      await new Promise(resolve => {
        document.addEventListener('DOMContentLoaded', resolve, {once: true});
      });
    }
    const id = token();
    const cross_origin = get_host_info().HTTP_REMOTE_ORIGIN;
    let stylesheet_origin;
    let subresource_origin;
    if (stylesheet === 'external') {
      stylesheet_origin =
          target === 'cross-origin' ? cross_origin : location.origin;
      subresource_origin = location.origin;
    } else {
      subresource_origin =
          target === 'cross-origin' ? cross_origin : location.origin;
    }

    const handler = {
      'image': 'image.py',
      'font': 'font.py',
      'svg': 'svg.py',
      'import': 'stylesheet.py',
    }[subresource];
    const subresource_url = new URL(
        `/common/security-features/subresource/${handler}`, subresource_origin);
    subresource_url.searchParams.set('id', id);
    if (subresource === 'import') {
      subresource_url.searchParams.set('type', 'stylesheet-only');
    }
    const url = `url("${subresource_url.href}${
        subresource === 'svg' ? '#target' : ''}" ${modifiers})`;

    
    let element;
    if (subresource === 'svg') {
      const svg_ns = 'http://www.w3.org/2000/svg';
      const svg = document.createElementNS(svg_ns, 'svg');
      element = document.createElementNS(svg_ns, 'path');
      element.setAttribute('d', 'M 50,5 95,100 5,100 z');
      svg.appendChild(element);
      document.body.appendChild(svg);
    } else if (subresource !== 'import') {
      element = document.createElement('div');
      element.textContent = 'X';
      document.body.appendChild(element);
    }
    const target_class = `target-${id}`;
    element?.classList.add(target_class);

    const declarations = {
      'image': `width: 100px; height: 100px; background-image: ${url};`,
      'font': `font-family: "font-${id}";`,
      'svg': `${svg_property}: ${url};`,
    }[subresource];
    let css = '';
    if (subresource === 'import') {
      css = `@import ${url};`;
    } else {
      if (subresource === 'font') {
        css = `@font-face { font-family: "font-${id}"; src: ${url}; } `;
      }
      css += `.${target_class} { ${declarations} }`;
    }

    let referrer_source = location.href.split('#')[0];
    if (stylesheet === 'external') {
      const css_url =
          new URL('/referrer-policy/css-integration/resources/stylesheet.py',
                  stylesheet_origin);
      css_url.searchParams.set('css', css);
      if (stylesheet_referrer_policy !== undefined) {
        css_url.searchParams.set('referrer-policy', stylesheet_referrer_policy);
      }
      referrer_source = css_url.href;
      await loadStyleSheet(css_url.href);
    } else if (stylesheet === 'inline') {
      const style = document.createElement('style');
      style.textContent = css;
      document.head.appendChild(style);
    } else {
      assert_true(
          ['image', 'svg'].includes(subresource),
          'Only images and SVG resources are tested in a style attribute');
      element.setAttribute('style', declarations);
    }

    const report =
        await waitForReport(t, `${subresource_url.href}&report-headers`);
    assert_own_property(report, 'headers');
    assert_equals(
        describeReferrer(report.referrer, referrer_source, stylesheet),
        expected);
  }, description);
}
