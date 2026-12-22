





'use strict';

const kHostInfo = get_host_info();
const kSubframeCases = [
  {
    name: 'same-site cross-origin iframe',
    origin: kHostInfo.HTTPS_REMOTE_ORIGIN,
  },
  {
    name: 'cross-site iframe',
    origin: kHostInfo.HTTPS_NOTSAMESITE_ORIGIN,
  },
];

for (const {name, origin} of kSubframeCases) {
  for (const method of kPickerMethods) {
    promise_test(
        async t => {
          const url =
              `${origin}/file-system-access/resources/picker-with-activation.html`;
          await verifyPickerRejectsWithActivationInIframe(
              t, method, url, {expectedOrigin: origin});
        },
        `${method}() rejects with SecurityError in ${name} with user ` +
            'activation.');
  }
}
