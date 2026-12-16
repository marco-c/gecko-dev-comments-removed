






type TabMetricsContext = import("../TabMetrics.sys.mjs").TabMetricsContext;
type TabGroupColor = import("../content/tabgroup.mjs").TabGroupColor;
type TabGroupId = import("../../sessionstore/TabGroupState.sys.mjs").TabGroupId;
type TabGroupStateData =
  import("../../sessionstore/TabGroupState.sys.mjs").TabGroupStateData;
type SavedTabGroupStateData =
  import("../../sessionstore/TabGroupState.sys.mjs").SavedTabGroupStateData;


type TabStateData = any;


type BrowserStatusFilter = nsIWebProgress & nsIWebProgressListener;

type BrowserSharingState =
  import("../../../../toolkit/content/widgets/browser-custom-element.mjs").BrowserSharingState;
type WebRTCSharingState =
  import("../../../../toolkit/content/widgets/browser-custom-element.mjs").WebRTCSharingState;



interface GeckoEventTarget {
  addEventListener(
    type: string,
    listener: EventListenerOrEventListenerObject | null,
    options?: boolean | AddEventListenerOptions,
    wantsUntrusted?: boolean | null
  ): void;
}


interface WeakReferenceTo<T> extends xpcIJSWeakReference {
  get(): T | null;
}
