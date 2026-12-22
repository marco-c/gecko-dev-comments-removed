








type MozTabbrowserTab = import("../content/tab.mjs").MozTabbrowserTab;

type MozTabbrowserTabs = import("../content/tabs.mjs").MozTabbrowserTabs;


type DragAndDropElement =
  | MozTabbrowserTab
  | MozTabbrowserTabGroupLabel
  | MozTabSplitViewWrapper;

type MozTabbrowserTabGroup =
  import("../content/tabgroup.mjs").MozTabbrowserTabGroup;

interface MozTabbrowserTabGroupLabel extends XULElement {
  
  
  pinned: false;
  splitview: null;

  container: MozTabbrowserTabs;
  group: MozTabbrowserTabGroup;

  
  elementIndex: number;

  
  multiselected: undefined;
}

type MozTabbrowserTabGroupMenu =
  import("../content/tabgroup-menu.mjs").MozTabbrowserTabGroupMenu;

type MozTabbrowserTabNoteMenu =
  import("../content/tabnote-menu.mjs").MozTabbrowserTabNoteMenu;

type MozAddressFooter =
  import("../content/address-footer.mjs").MozAddressFooter;

type MozTabSplitViewWrapper =
  import("../content/tabsplitview.mjs").MozTabSplitViewWrapper;



type TabSplitViewStateData =
  import("../content/tabsplitview.mjs").TabSplitViewStateData;



interface MozFindbar extends XULElement {
  browser: MozBrowser;
  readonly _findField: HTMLInputElement;
  readonly FIND_NORMAL: number;
  findMode: number;
  close(noAnim?: boolean): void;
  onFindCommand(): Promise<void>;
}



interface MozNotificationBox {
  readonly stack: XULElement;
  
  readonly _stack?: XULElement;
  readonly PRIORITY_INFO_MEDIUM: number;
  getNotificationWithValue(value: string): MozNotificationMessage | null;
  appendNotification(
    type: string,
    notification: {
      label: MozNotificationLabel;
      image?: string;
      priority: number;
    },
    buttons?: object[]
  ): Promise<MozNotificationMessage>;
}

type MozNotificationLabel = string | { "l10n-id": string };



interface MozNotificationMessage extends HTMLElement {
  label: MozNotificationLabel;
}



interface MozNamedDeck extends HTMLElement {
  selectedViewName: string;
}



interface MozToolbarbutton extends XULElement {
  readonly menupopup: XULPopupElement | null;
  readonly icon: Element | null;
  readonly iconImage: Element | null;
  disabled: boolean;
}





interface MozMenuItemBase extends XULElement {
  disabled: boolean;
}



interface MozCheckbox extends HTMLElement {
  label: string;
  iconSrc: string;
  checked: boolean;
}



interface MozVisualPicker extends HTMLElement {
  name: string;
  value: string | null;
  disabled: boolean;
}



interface MozVisualPickerItem extends HTMLElement {
  value: string;
}



interface MozArrowScrollbox extends XULElement {
  readonly scrollbox: Element;
  readonly overflowing: boolean;
  smoothScroll: boolean;
  readonly scrollClientRect: DOMRect;
  readonly scrollbox: XULElement;
  readonly scrollIncrement: number;
  readonly scrollPosition: number;
  readonly startEndProps: ["top", "bottom"] | ["left", "right"];
  readonly _scrollButtonUp: Element;
  readonly _scrollButtonDown: Element;
  _getScrollableElements(): Element[];
  _canScrollToElement(element: Element): boolean;
  ensureElementIsVisible(element: Element, aInstant?: boolean): void;
  cancelEnsureElementIsVisible(): void;
  scrollByPixels(aPixels: number, aInstant?: boolean): void;
}



interface SidebarPinsPromo extends HTMLElement {
  readonly shouldRender: boolean;
}



interface MozTabpanels extends MozXULElement {
  
  splitViewPanels: string[];
  updateSelectedIndex(index: number): void;
  removeTabsFromSplitview(tabs: MozTabbrowserTab[]): void;
  suspendSplitViewPanels(tabs: MozTabbrowserTab[]): void;
}
