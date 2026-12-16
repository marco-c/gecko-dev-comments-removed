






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



interface TabbrowserProgressNotifications
  extends
    Pick<
      nsIWebProgressListener,
      | "onStateChange"
      | "onProgressChange"
      | "onLocationChange"
      | "onStatusChange"
      | "onSecurityChange"
      | "onContentBlockingEvent"
    >,
    Pick<nsIWebProgressListener2, "onRefreshAttempted"> {
  onLinkIconAvailable(iconURL: string | null, originalURL: string | null): void;
}




interface TabbrowserGlobalProgressNotifications extends Omit<
  TabbrowserProgressNotifications,
  "onLocationChange" | "onContentBlockingEvent"
> {
  onLocationChange(
    webProgress: nsIWebProgress,
    request: nsIRequest | null,
    location: nsIURI,
    flags: number,
    isSimulated?: boolean
  ): void;
  onContentBlockingEvent(
    webProgress: nsIWebProgress,
    request: nsIRequest | null,
    event: number,
    isSimulated?: boolean
  ): void;
  onUpdateCurrentBrowser(
    stateFlags: number,
    status: number,
    message: string,
    totalProgress: number
  ): void;
}


type TabbrowserProgressListener =
  Partial<TabbrowserGlobalProgressNotifications>;




type TabbrowserTabsProgressListener = {
  [K in keyof TabbrowserProgressNotifications]?: (
    browser: MozBrowser,
    ...args: Parameters<TabbrowserProgressNotifications[K]>
  ) => ReturnType<TabbrowserProgressNotifications[K]>;
};
