



#ifndef nsHtml5TokenizerLoopPoliciesSIMD_h
#define nsHtml5TokenizerLoopPoliciesSIMD_h

#include "mozilla/Attributes.h"
#include "mozilla/htmlaccel/htmlaccelNotInline.h"
#include "mozilla/Utf16.h"

#include "nsHtml5Tokenizer.h"
#include "nsHtml5TreeBuilder.h"
class nsHtml5Highlighter;

struct nsHtml5DataWriteThroughSIMD {
  




  template <int32_t (*Accelerate)(const char16_t*, const char16_t*, char16_t*)>
  MOZ_ALWAYS_INLINE_EVEN_DEBUG static int32_t accelerate(
      nsHtml5Tokenizer* aTokenizer, char16_t* buf, int32_t pos,
      int32_t endPos) {
    nsHtml5TreeBuilder* treeBuilder = aTokenizer->tokenHandler;
    if (!treeBuilder->AllowsCharacterWriteThrough()) {
      return -1;
    }
    MOZ_ASSERT(!aTokenizer->viewingXmlSource);
    MOZ_ASSERT(aTokenizer->cstart <= pos);
    if (MOZ_UNLIKELY(pos > aTokenizer->cstart)) {
      treeBuilder->characters(buf, aTokenizer->cstart,
                              pos - aTokenizer->cstart);
    }
    int32_t skip =
        treeBuilder->DropLeadingLineFeedForWriteThrough(buf[pos]) ? 1 : 0;
    int32_t start = pos + skip;
    int32_t len = endPos - start;
    int32_t available;
    char16_t* out = treeBuilder->CharBufferWriteThroughSpace(available);
    if (len > available) {
      MOZ_DIAGNOSTIC_ASSERT(false,
                            "charBuffer has not been extended correctly.");
      len = available;
    }
    int32_t advance = Accelerate(buf + start, buf + start + len, out);
    if (advance) {
      treeBuilder->CommitCharBufferWriteThrough(advance);
    }
    aTokenizer->cstart = start + advance;
    return skip + advance;
  }
};








struct nsHtml5FastestPolicySIMD {
  static const bool reportErrors = false;
  MOZ_ALWAYS_INLINE_EVEN_DEBUG static int32_t transition(
      nsHtml5Highlighter* aHighlighter, int32_t aState, bool aReconsume,
      int32_t aPos) {
    return aState;
  }
  MOZ_ALWAYS_INLINE_EVEN_DEBUG static void completedNamedCharacterReference(
      nsHtml5Highlighter* aHighlighter) {}

  MOZ_ALWAYS_INLINE_EVEN_DEBUG static int32_t accelerateAdvancementData(
      nsHtml5Tokenizer* aTokenizer, char16_t* buf, int32_t pos,
      int32_t endPos) {
    
    
    
    
    
    if (endPos - pos < 16) {
      return 0;
    }
    if (buf[pos] == '<') {
      
      
      
      return 0;
    }
    int32_t advance = nsHtml5DataWriteThroughSIMD::accelerate<
        mozilla::htmlaccel::AccelerateDataWriteThroughFastest>(aTokenizer, buf,
                                                               pos, endPos);
    if (advance >= 0) {
      return advance;
    }
    return mozilla::htmlaccel::AccelerateDataFastest(buf + pos, buf + endPos);
  }

  MOZ_ALWAYS_INLINE_EVEN_DEBUG static int32_t accelerateAdvancementRawtext(
      nsHtml5Tokenizer* aTokenizer, char16_t* buf, int32_t pos,
      int32_t endPos) {
    
    
    
    
    
    if (endPos - pos < 16) {
      return 0;
    }
    if (buf[pos] == '<') {
      
      return 0;
    }
    return mozilla::htmlaccel::AccelerateRawtextFastest(buf + pos,
                                                        buf + endPos);
  }

  MOZ_ALWAYS_INLINE_EVEN_DEBUG static int32_t
  accelerateAdvancementScriptDataEscaped(nsHtml5Tokenizer* aTokenizer,
                                         char16_t* buf, int32_t pos,
                                         int32_t endPos) {
    return mozilla::htmlaccel::AccelerateScriptDataEscapedFastest(buf + pos,
                                                                  buf + endPos);
  }

  MOZ_ALWAYS_INLINE_EVEN_DEBUG static int32_t accelerateAdvancementComment(
      nsHtml5Tokenizer* aTokenizer, char16_t* buf, int32_t pos,
      int32_t endPos) {
    int32_t len = endPos - pos;
    int32_t strBufAvailable = aTokenizer->strBuf.length - aTokenizer->strBufLen;
    if (len > strBufAvailable) {
      MOZ_DIAGNOSTIC_ASSERT(false, "strBuf has not been extended correctly.");
      len = strBufAvailable;
    }
    int32_t advance = mozilla::htmlaccel::AccelerateCommentFastest(
        buf + pos, buf + pos + len, aTokenizer->strBuf + aTokenizer->strBufLen);
    aTokenizer->strBufLen += advance;
    return advance;
  }

  MOZ_ALWAYS_INLINE_EVEN_DEBUG static int32_t
  accelerateAdvancementAttributeValueSingleQuoted(nsHtml5Tokenizer* aTokenizer,
                                                  char16_t* buf, int32_t pos,
                                                  int32_t endPos) {
    int32_t len = endPos - pos;
    int32_t strBufAvailable = aTokenizer->strBuf.length - aTokenizer->strBufLen;
    if (len > strBufAvailable) {
      MOZ_DIAGNOSTIC_ASSERT(false, "strBuf has not been extended correctly.");
      len = strBufAvailable;
    }
    int32_t advance =
        mozilla::htmlaccel::AccelerateAttributeValueSingleQuotedFastest(
            buf + pos, buf + pos + len,
            aTokenizer->strBuf + aTokenizer->strBufLen);
    aTokenizer->strBufLen += advance;
    return advance;
  }

  MOZ_ALWAYS_INLINE_EVEN_DEBUG static int32_t
  accelerateAdvancementAttributeValueDoubleQuoted(nsHtml5Tokenizer* aTokenizer,
                                                  char16_t* buf, int32_t pos,
                                                  int32_t endPos) {
    int32_t len = endPos - pos;
    int32_t strBufAvailable = aTokenizer->strBuf.length - aTokenizer->strBufLen;
    if (len > strBufAvailable) {
      MOZ_DIAGNOSTIC_ASSERT(false, "strBuf has not been extended correctly.");
      len = strBufAvailable;
    }
    int32_t advance =
        mozilla::htmlaccel::AccelerateAttributeValueDoubleQuotedFastest(
            buf + pos, buf + pos + len,
            aTokenizer->strBuf + aTokenizer->strBufLen);
    aTokenizer->strBufLen += advance;
    return advance;
  }

  MOZ_ALWAYS_INLINE_EVEN_DEBUG static int32_t accelerateAdvancementCdataSection(
      nsHtml5Tokenizer* aTokenizer, char16_t* buf, int32_t pos,
      int32_t endPos) {
    return mozilla::htmlaccel::AccelerateCdataSectionFastest(buf + pos,
                                                             buf + endPos);
  }

  MOZ_ALWAYS_INLINE_EVEN_DEBUG static int32_t accelerateAdvancementPlaintext(
      nsHtml5Tokenizer* aTokenizer, char16_t* buf, int32_t pos,
      int32_t endPos) {
    return mozilla::htmlaccel::AcceleratePlaintextFastest(buf + pos,
                                                          buf + endPos);
  }

  MOZ_ALWAYS_INLINE_EVEN_DEBUG static char16_t checkChar(
      nsHtml5Tokenizer* aTokenizer, char16_t* buf, int32_t pos) {
    return buf[pos];
  }

  MOZ_ALWAYS_INLINE_EVEN_DEBUG static void silentCarriageReturn(
      nsHtml5Tokenizer* aTokenizer) {
    aTokenizer->lastCR = true;
  }

  MOZ_ALWAYS_INLINE_EVEN_DEBUG static void silentLineFeed(
      nsHtml5Tokenizer* aTokenizer) {}
};






struct nsHtml5LineColPolicySIMD {
  static const bool reportErrors = false;
  MOZ_ALWAYS_INLINE_EVEN_DEBUG static int32_t transition(
      nsHtml5Highlighter* aHighlighter, int32_t aState, bool aReconsume,
      int32_t aPos) {
    return aState;
  }
  MOZ_ALWAYS_INLINE_EVEN_DEBUG static void completedNamedCharacterReference(
      nsHtml5Highlighter* aHighlighter) {}

  MOZ_ALWAYS_INLINE_EVEN_DEBUG static int32_t accelerateAdvancementData(
      nsHtml5Tokenizer* aTokenizer, char16_t* buf, int32_t pos,
      int32_t endPos) {
    
    
    
    
    
    if (endPos - pos < 16) {
      return 0;
    }
    char16_t c = buf[pos];
    if (c == '<' || c == '\n') {
      
      
      
      
      return 0;
    }
    int32_t advance = nsHtml5DataWriteThroughSIMD::accelerate<
        mozilla::htmlaccel::AccelerateDataWriteThroughLineCol>(aTokenizer, buf,
                                                               pos, endPos);
    if (advance < 0) {
      advance =
          mozilla::htmlaccel::AccelerateDataLineCol(buf + pos, buf + endPos);
    }
    if (!advance) {
      
      return 0;
    }
    if (MOZ_UNLIKELY(aTokenizer->nextCharOnNewLine)) {
      
      
      
      
      aTokenizer->line++;
      aTokenizer->col = advance;
      aTokenizer->nextCharOnNewLine = false;
    } else {
      aTokenizer->col += advance;
    }
    return advance;
  }

  MOZ_ALWAYS_INLINE_EVEN_DEBUG static int32_t accelerateAdvancementRawtext(
      nsHtml5Tokenizer* aTokenizer, char16_t* buf, int32_t pos,
      int32_t endPos) {
    
    
    
    
    
    if (endPos - pos < 16) {
      return 0;
    }
    char16_t c = buf[pos];
    if (c == '<' || c == '\n') {
      
      
      
      
      return 0;
    }
    int32_t advance =
        mozilla::htmlaccel::AccelerateRawtextLineCol(buf + pos, buf + endPos);
    if (!advance) {
      
      return 0;
    }
    if (MOZ_UNLIKELY(aTokenizer->nextCharOnNewLine)) {
      
      
      
      
      aTokenizer->line++;
      aTokenizer->col = advance;
      aTokenizer->nextCharOnNewLine = false;
    } else {
      aTokenizer->col += advance;
    }
    return advance;
  }

  MOZ_ALWAYS_INLINE_EVEN_DEBUG static int32_t
  accelerateAdvancementScriptDataEscaped(nsHtml5Tokenizer* aTokenizer,
                                         char16_t* buf, int32_t pos,
                                         int32_t endPos) {
    int32_t advance = mozilla::htmlaccel::AccelerateScriptDataEscapedLineCol(
        buf + pos, buf + endPos);
    if (!advance) {
      
      return 0;
    }
    if (MOZ_UNLIKELY(aTokenizer->nextCharOnNewLine)) {
      
      
      
      
      aTokenizer->line++;
      aTokenizer->col = advance;
      aTokenizer->nextCharOnNewLine = false;
    } else {
      aTokenizer->col += advance;
    }
    return advance;
  }

  MOZ_ALWAYS_INLINE_EVEN_DEBUG static int32_t accelerateAdvancementComment(
      nsHtml5Tokenizer* aTokenizer, char16_t* buf, int32_t pos,
      int32_t endPos) {
    int32_t len = endPos - pos;
    int32_t strBufAvailable = aTokenizer->strBuf.length - aTokenizer->strBufLen;
    if (len > strBufAvailable) {
      MOZ_DIAGNOSTIC_ASSERT(false, "strBuf has not been extended correctly.");
      len = strBufAvailable;
    }
    int32_t advance = mozilla::htmlaccel::AccelerateCommentLineCol(
        buf + pos, buf + pos + len, aTokenizer->strBuf + aTokenizer->strBufLen);
    if (!advance) {
      
      return 0;
    }
    if (MOZ_UNLIKELY(aTokenizer->nextCharOnNewLine)) {
      
      
      
      
      aTokenizer->line++;
      aTokenizer->col = advance;
      aTokenizer->nextCharOnNewLine = false;
    } else {
      aTokenizer->col += advance;
    }
    aTokenizer->strBufLen += advance;
    return advance;
  }

  MOZ_ALWAYS_INLINE_EVEN_DEBUG static int32_t
  accelerateAdvancementAttributeValueSingleQuoted(nsHtml5Tokenizer* aTokenizer,
                                                  char16_t* buf, int32_t pos,
                                                  int32_t endPos) {
    int32_t len = endPos - pos;
    int32_t strBufAvailable = aTokenizer->strBuf.length - aTokenizer->strBufLen;
    if (len > strBufAvailable) {
      MOZ_DIAGNOSTIC_ASSERT(false, "strBuf has not been extended correctly.");
      len = strBufAvailable;
    }
    int32_t advance =
        mozilla::htmlaccel::AccelerateAttributeValueSingleQuotedLineCol(
            buf + pos, buf + pos + len,
            aTokenizer->strBuf + aTokenizer->strBufLen);
    if (!advance) {
      
      return 0;
    }
    if (MOZ_UNLIKELY(aTokenizer->nextCharOnNewLine)) {
      
      
      
      
      aTokenizer->line++;
      aTokenizer->col = advance;
      aTokenizer->nextCharOnNewLine = false;
    } else {
      aTokenizer->col += advance;
    }
    aTokenizer->strBufLen += advance;
    return advance;
  }

  MOZ_ALWAYS_INLINE_EVEN_DEBUG static int32_t
  accelerateAdvancementAttributeValueDoubleQuoted(nsHtml5Tokenizer* aTokenizer,
                                                  char16_t* buf, int32_t pos,
                                                  int32_t endPos) {
    int32_t len = endPos - pos;
    int32_t strBufAvailable = aTokenizer->strBuf.length - aTokenizer->strBufLen;
    if (len > strBufAvailable) {
      MOZ_DIAGNOSTIC_ASSERT(false, "strBuf has not been extended correctly.");
      len = strBufAvailable;
    }
    int32_t advance =
        mozilla::htmlaccel::AccelerateAttributeValueDoubleQuotedLineCol(
            buf + pos, buf + pos + len,
            aTokenizer->strBuf + aTokenizer->strBufLen);
    if (!advance) {
      
      return 0;
    }
    if (MOZ_UNLIKELY(aTokenizer->nextCharOnNewLine)) {
      
      
      
      
      aTokenizer->line++;
      aTokenizer->col = advance;
      aTokenizer->nextCharOnNewLine = false;
    } else {
      aTokenizer->col += advance;
    }
    aTokenizer->strBufLen += advance;
    return advance;
  }

  MOZ_ALWAYS_INLINE_EVEN_DEBUG static int32_t accelerateAdvancementCdataSection(
      nsHtml5Tokenizer* aTokenizer, char16_t* buf, int32_t pos,
      int32_t endPos) {
    int32_t advance = mozilla::htmlaccel::AccelerateCdataSectionLineCol(
        buf + pos, buf + endPos);
    if (!advance) {
      
      return 0;
    }
    if (MOZ_UNLIKELY(aTokenizer->nextCharOnNewLine)) {
      
      
      
      
      aTokenizer->line++;
      aTokenizer->col = advance;
      aTokenizer->nextCharOnNewLine = false;
    } else {
      aTokenizer->col += advance;
    }
    return advance;
  }

  MOZ_ALWAYS_INLINE_EVEN_DEBUG static int32_t accelerateAdvancementPlaintext(
      nsHtml5Tokenizer* aTokenizer, char16_t* buf, int32_t pos,
      int32_t endPos) {
    int32_t advance =
        mozilla::htmlaccel::AcceleratePlaintextLineCol(buf + pos, buf + endPos);
    if (!advance) {
      
      return 0;
    }
    if (MOZ_UNLIKELY(aTokenizer->nextCharOnNewLine)) {
      
      
      
      
      aTokenizer->line++;
      aTokenizer->col = advance;
      aTokenizer->nextCharOnNewLine = false;
    } else {
      aTokenizer->col += advance;
    }
    return advance;
  }

  MOZ_ALWAYS_INLINE_EVEN_DEBUG static char16_t checkChar(
      nsHtml5Tokenizer* aTokenizer, char16_t* buf, int32_t pos) {
    
    
    
    
    char16_t c = buf[pos];
    if (MOZ_UNLIKELY(aTokenizer->nextCharOnNewLine)) {
      
      
      
      
      aTokenizer->line++;
      aTokenizer->col = 1;
      aTokenizer->nextCharOnNewLine = false;
    } else if (MOZ_LIKELY(!mozilla::IsLowSurrogate(c))) {
      
      
      
      
      
      
      
      
      
      
      
      
      
      
      
      aTokenizer->col++;
    }
    return c;
  }

  MOZ_ALWAYS_INLINE_EVEN_DEBUG static void silentCarriageReturn(
      nsHtml5Tokenizer* aTokenizer) {
    aTokenizer->nextCharOnNewLine = true;
    aTokenizer->lastCR = true;
  }

  MOZ_ALWAYS_INLINE_EVEN_DEBUG static void silentLineFeed(
      nsHtml5Tokenizer* aTokenizer) {
    aTokenizer->nextCharOnNewLine = true;
  }
};





struct nsHtml5ViewSourcePolicySIMD {
  static const bool reportErrors = true;
  MOZ_ALWAYS_INLINE_EVEN_DEBUG static int32_t transition(
      nsHtml5Highlighter* aHighlighter, int32_t aState, bool aReconsume,
      int32_t aPos) {
    return aHighlighter->Transition(aState, aReconsume, aPos);
  }
  MOZ_ALWAYS_INLINE_EVEN_DEBUG static void completedNamedCharacterReference(
      nsHtml5Highlighter* aHighlighter) {
    aHighlighter->CompletedNamedCharacterReference();
  }

  MOZ_ALWAYS_INLINE_EVEN_DEBUG static int32_t accelerateAdvancementData(
      nsHtml5Tokenizer* aTokenizer, char16_t* buf, int32_t pos,
      int32_t endPos) {
    
    
    
    
    
    if (endPos - pos < 16) {
      return 0;
    }
    char16_t c = buf[pos];
    if (c == '<' || c == '\n') {
      
      
      
      
      return 0;
    }
    return mozilla::htmlaccel::AccelerateDataViewSource(buf + pos,
                                                        buf + endPos);
  }

  MOZ_ALWAYS_INLINE_EVEN_DEBUG static int32_t accelerateAdvancementRawtext(
      nsHtml5Tokenizer* aTokenizer, char16_t* buf, int32_t pos,
      int32_t endPos) {
    
    
    
    
    
    if (endPos - pos < 16) {
      return 0;
    }
    char16_t c = buf[pos];
    if (c == '<' || c == '\n') {
      
      
      
      
      return 0;
    }
    return mozilla::htmlaccel::AccelerateRawtextViewSource(buf + pos,
                                                           buf + endPos);
  }

  MOZ_ALWAYS_INLINE_EVEN_DEBUG static int32_t
  accelerateAdvancementScriptDataEscaped(nsHtml5Tokenizer* aTokenizer,
                                         char16_t* buf, int32_t pos,
                                         int32_t endPos) {
    return mozilla::htmlaccel::AccelerateScriptDataEscapedViewSource(
        buf + pos, buf + endPos);
  }

  MOZ_ALWAYS_INLINE_EVEN_DEBUG static int32_t accelerateAdvancementComment(
      nsHtml5Tokenizer* aTokenizer, char16_t* buf, int32_t pos,
      int32_t endPos) {
    int32_t len = endPos - pos;
    int32_t strBufAvailable = aTokenizer->strBuf.length - aTokenizer->strBufLen;
    if (len > strBufAvailable) {
      MOZ_DIAGNOSTIC_ASSERT(false, "strBuf has not been extended correctly.");
      len = strBufAvailable;
    }
    int32_t advance = mozilla::htmlaccel::AccelerateCommentViewSource(
        buf + pos, buf + pos + len, aTokenizer->strBuf + aTokenizer->strBufLen);
    aTokenizer->strBufLen += advance;
    return advance;
  }

  MOZ_ALWAYS_INLINE_EVEN_DEBUG static int32_t
  accelerateAdvancementAttributeValueSingleQuoted(nsHtml5Tokenizer* aTokenizer,
                                                  char16_t* buf, int32_t pos,
                                                  int32_t endPos) {
    int32_t len = endPos - pos;
    int32_t strBufAvailable = aTokenizer->strBuf.length - aTokenizer->strBufLen;
    if (len > strBufAvailable) {
      MOZ_DIAGNOSTIC_ASSERT(false, "strBuf has not been extended correctly.");
      len = strBufAvailable;
    }
    int32_t advance =
        mozilla::htmlaccel::AccelerateAttributeValueSingleQuotedViewSource(
            buf + pos, buf + pos + len,
            aTokenizer->strBuf + aTokenizer->strBufLen);
    aTokenizer->strBufLen += advance;
    return advance;
  }

  MOZ_ALWAYS_INLINE_EVEN_DEBUG static int32_t
  accelerateAdvancementAttributeValueDoubleQuoted(nsHtml5Tokenizer* aTokenizer,
                                                  char16_t* buf, int32_t pos,
                                                  int32_t endPos) {
    int32_t len = endPos - pos;
    int32_t strBufAvailable = aTokenizer->strBuf.length - aTokenizer->strBufLen;
    if (len > strBufAvailable) {
      MOZ_DIAGNOSTIC_ASSERT(false, "strBuf has not been extended correctly.");
      len = strBufAvailable;
    }
    int32_t advance =
        mozilla::htmlaccel::AccelerateAttributeValueDoubleQuotedViewSource(
            buf + pos, buf + pos + len,
            aTokenizer->strBuf + aTokenizer->strBufLen);
    aTokenizer->strBufLen += advance;
    return advance;
  }

  MOZ_ALWAYS_INLINE_EVEN_DEBUG static int32_t accelerateAdvancementCdataSection(
      nsHtml5Tokenizer* aTokenizer, char16_t* buf, int32_t pos,
      int32_t endPos) {
    return mozilla::htmlaccel::AccelerateCdataSectionViewSource(buf + pos,
                                                                buf + endPos);
  }

  MOZ_ALWAYS_INLINE_EVEN_DEBUG static int32_t accelerateAdvancementPlaintext(
      nsHtml5Tokenizer* aTokenizer, char16_t* buf, int32_t pos,
      int32_t endPos) {
    return mozilla::htmlaccel::AcceleratePlaintextViewSource(buf + pos,
                                                             buf + endPos);
  }

  MOZ_ALWAYS_INLINE_EVEN_DEBUG static char16_t checkChar(
      nsHtml5Tokenizer* aTokenizer, char16_t* buf, int32_t pos) {
    return buf[pos];
  }

  MOZ_ALWAYS_INLINE_EVEN_DEBUG static void silentCarriageReturn(
      nsHtml5Tokenizer* aTokenizer) {
    aTokenizer->line++;
    aTokenizer->lastCR = true;
  }

  MOZ_ALWAYS_INLINE_EVEN_DEBUG static void silentLineFeed(
      nsHtml5Tokenizer* aTokenizer) {
    aTokenizer->line++;
  }
};

#endif  
