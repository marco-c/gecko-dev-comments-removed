



#include "gtest/gtest.h"
#include "mozilla/widget/IMEData.h"

namespace mozilla::widget {

using TextChangeData = IMENotification::TextChangeData;





TEST(IMENotificationTextChangeDataTest, OnSequentiallyInsertingText)
{
  TextChangeData data;
  
  data.MergeWith(TextChangeData(10, 10, 20, false, false));
  
  data.MergeWith(TextChangeData(20, 20, 35, false, false));
  EXPECT_EQ(data.mStartOffset, 10u)
      << "mStartOffset should be the first offset";
  EXPECT_EQ(data.mRemovedEndOffset, 10u )
      << "mRemovedEndOffset should be the first end of removed text";
  EXPECT_EQ(data.mAddedEndOffset, 35u)
      << "mAddedEndOffset should be the last end of added text";
}

TEST(IMENotificationTextChangeDataTest,
     OnRemovingShorterRangeAndRemovingLongerRange)
{
  TextChangeData data;
  
  data.MergeWith(TextChangeData(10, 20, 10, false, false));
  
  data.MergeWith(TextChangeData(10, 30, 10, false, false));
  EXPECT_EQ(data.mStartOffset, 10u)
      << "mStartOffset should be the first offset";
  EXPECT_EQ(data.mRemovedEndOffset, 40u )
      << "mRemovedEndOffset should be the the last end of removed text with "
         "already removed length";
  EXPECT_EQ(data.mAddedEndOffset, 10u)
      << "mAddedEndOffset should be the last end of added text";
}

TEST(IMENotificationTextChangeDataTest,
     OnRemovingLongerRangeAndRemovingShorterRange)
{
  TextChangeData data;
  
  data.MergeWith(TextChangeData(10, 20, 10, false, false));
  
  data.MergeWith(TextChangeData(10, 15, 10, false, false));
  EXPECT_EQ(data.mStartOffset, 10u)
      << "mStartOffset should be the first offset";
  EXPECT_EQ(data.mRemovedEndOffset, 25u )
      << "mRemovedEndOffset should be the the last end of removed text with "
         "already removed length";
  EXPECT_EQ(data.mAddedEndOffset, 10u)
      << "mAddedEndOffset should be the last end of added text";
}

TEST(IMENotificationTextChangeDataTest, OnInsertingTextAfterInsertedPosition)
{
  TextChangeData data;
  
  data.MergeWith(TextChangeData(10, 10, 20, false, false));
  
  data.MergeWith(TextChangeData(55, 55, 60, false, false));
  EXPECT_EQ(data.mStartOffset, 10u)
      << "mStartOffset should be the smallest offset";
  EXPECT_EQ(data.mRemovedEndOffset, 45u )
      << "mRemovedEndOffset should be the the largest end of removed text "
         "without already added length";
  EXPECT_EQ(data.mAddedEndOffset, 60u)
      << "mAddedEndOffset should be the last end of added text";
}

TEST(IMENotificationTextChangeDataTest, OnRemovingTextAfterRemovedPosition)
{
  TextChangeData data;
  
  data.MergeWith(TextChangeData(10, 20, 10, false, false));
  
  data.MergeWith(TextChangeData(55, 68, 55, false, false));
  EXPECT_EQ(data.mStartOffset, 10u)
      << "mStartOffset should be the smallest offset";
  EXPECT_EQ(data.mRemovedEndOffset, 78u )
      << "mRemovedEndOffset should be the the largest end of removed text with "
         "already removed length";
  EXPECT_EQ(data.mAddedEndOffset, 55u)
      << "mAddedEndOffset should be the largest end of added text";
}

TEST(IMENotificationTextChangeDataTest,
     OnSequentiallyInsertingTextAfterReplacingText1)
{
  TextChangeData data;
  
  data.MergeWith(TextChangeData(30, 35, 32, false, false));
  
  data.MergeWith(TextChangeData(32, 32, 40, false, false));
  EXPECT_EQ(data.mStartOffset, 30u)
      << "mStartOffset should be the smallest offset";
  EXPECT_EQ(data.mRemovedEndOffset, 35u )
      << "mRemovedEndOffset should be the the first end of removed text";
  EXPECT_EQ(data.mAddedEndOffset, 40u)
      << "mAddedEndOffset should be the last end of added text";
}

TEST(IMENotificationTextChangeDataTest,
     OnSequentiallyInsertingTextAfterReplacingText2)
{
  TextChangeData data;
  
  data.MergeWith(TextChangeData(30, 35, 32, false, false));
  
  data.MergeWith(TextChangeData(32, 32, 33, false, false));
  EXPECT_EQ(data.mStartOffset, 30u)
      << "mStartOffset should be the smallest offset";
  EXPECT_EQ(data.mRemovedEndOffset, 35u )
      << "mRemovedEndOffset should be the the first end of removed text";
  EXPECT_EQ(data.mAddedEndOffset, 33u)
      << "mAddedEndOffset should be the last end of added text";
}

TEST(IMENotificationTextChangeDataTest,
     OnRemovingTextAndReplacingTextAfterTheRemovedPosition1)
{
  TextChangeData data;
  
  data.MergeWith(TextChangeData(30, 35, 30, false, false));
  
  data.MergeWith(TextChangeData(32, 34, 48, false, false));
  EXPECT_EQ(data.mStartOffset, 30u)
      << "mStartOffset should be the smallest offset";
  EXPECT_EQ(data.mRemovedEndOffset, 39u )
      << "mRemovedEndOffset should be the the first end of removed text "
         "without already removed text";
  EXPECT_EQ(data.mAddedEndOffset, 48u)
      << "mAddedEndOffset should be the last end of added text";
}

TEST(IMENotificationTextChangeDataTest,
     OnRemovingTextAndReplacingTextAfterTheRemovedPosition2)
{
  TextChangeData data;
  
  data.MergeWith(TextChangeData(30, 35, 30, false, false));
  
  data.MergeWith(TextChangeData(32, 38, 36, false, false));
  EXPECT_EQ(data.mStartOffset, 30u)
      << "mStartOffset should be the smallest offset";
  EXPECT_EQ(data.mRemovedEndOffset, 43u )
      << "mRemovedEndOffset should be the the first end of removed text "
         "without already removed text";
  EXPECT_EQ(data.mAddedEndOffset, 36u)
      << "mAddedEndOffset should be the last end of added text";
}





TEST(IMENotificationTextChangeDataTest,
     OnInsertingTextAndReplacingPartOfInsertedText1)
{
  TextChangeData data;
  
  data.MergeWith(TextChangeData(50, 50, 55, false, false));
  
  data.MergeWith(TextChangeData(53, 60, 54, false, false));
  EXPECT_EQ(data.mStartOffset, 50u)
      << "mStartOffset should be the smallest offset";
  EXPECT_EQ(data.mRemovedEndOffset, 55u )
      << "mRemovedEndOffset should be the the last end of removed text without "
         "already added text length";
  EXPECT_EQ(data.mAddedEndOffset, 54u)
      << "mAddedEndOffset should be the last end of added text";
}

TEST(IMENotificationTextChangeDataTest,
     OnInsertingTextAndReplacingPartOfInsertedText2)
{
  TextChangeData data;
  
  data.MergeWith(TextChangeData(50, 50, 55, false, false));
  
  data.MergeWith(TextChangeData(54, 62, 68, false, false));
  EXPECT_EQ(data.mStartOffset, 50u)
      << "mStartOffset should be the smallest offset";
  EXPECT_EQ(data.mRemovedEndOffset, 57u )
      << "mRemovedEndOffset should be the the last end of removed text without "
         "already added text length";
  EXPECT_EQ(data.mAddedEndOffset, 68u)
      << "mAddedEndOffset should be the last end of added text";
}

TEST(IMENotificationTextChangeDataTest,
     OnReplacingTextAndReplacingPartOfReplacedTextAgain1)
{
  TextChangeData data;
  
  data.MergeWith(TextChangeData(36, 48, 45, false, false));
  
  data.MergeWith(TextChangeData(43, 50, 49, false, false));
  EXPECT_EQ(data.mStartOffset, 36u)
      << "mStartOffset should be the smallest offset";
  EXPECT_EQ(data.mRemovedEndOffset, 53u )
      << "mRemovedEndOffset should be the the last end of removed text without "
         "already removed text length";
  EXPECT_EQ(data.mAddedEndOffset, 49u)
      << "mAddedEndOffset should be the last end of added text";
}

TEST(IMENotificationTextChangeDataTest,
     OnReplacingTextAndReplacingPartOfReplacedTextAgain2)
{
  TextChangeData data;
  
  data.MergeWith(TextChangeData(36, 52, 53, false, false));
  
  data.MergeWith(TextChangeData(43, 68, 61, false, false));
  EXPECT_EQ(data.mStartOffset, 36u)
      << "mStartOffset should be the smallest offset";
  EXPECT_EQ(data.mRemovedEndOffset, 67u )
      << "mRemovedEndOffset should be the the last end of removed text without "
         "already added text length";
  EXPECT_EQ(data.mAddedEndOffset, 61u)
      << "mAddedEndOffset should be the last end of added text";
}





TEST(IMENotificationTextChangeDataTest, OnInsertingTextAfterInsertedText)
{
  TextChangeData data;
  
  data.MergeWith(TextChangeData(10, 10, 20, false, false));
  
  data.MergeWith(TextChangeData(15, 15, 30, false, false));
  EXPECT_EQ(data.mStartOffset, 10u)
      << "mStartOffset should be the smallest offset";
  EXPECT_EQ(data.mRemovedEndOffset, 10u)
      << "mRemovedEndOffset should be the the first end of removed text";
  EXPECT_EQ(data.mAddedEndOffset, 35u )
      << "mAddedEndOffset should be the first end of added text with added "
         "text length by the new change";
}

TEST(IMENotificationTextChangeDataTest,
     OnReplacingTextStartingFromMiddleOfInsertedText)
{
  TextChangeData data;
  
  data.MergeWith(TextChangeData(50, 50, 55, false, false));
  
  data.MergeWith(TextChangeData(52, 53, 56, false, false));
  EXPECT_EQ(data.mStartOffset, 50u)
      << "mStartOffset should be the smallest offset";
  EXPECT_EQ(data.mRemovedEndOffset, 50u)
      << "mRemovedEndOffset should be the the first end of removed text";
  EXPECT_EQ(data.mAddedEndOffset, 58u )
      << "mAddedEndOffset should be the first end of added text with added "
         "text length by the new change";
}

TEST(IMENotificationTextChangeDataTest,
     OnReplacingTextStartingFromMiddleOfReplacedText1)
{
  TextChangeData data;
  
  data.MergeWith(TextChangeData(36, 48, 45, false, false));
  
  data.MergeWith(TextChangeData(37, 38, 50, false, false));
  EXPECT_EQ(data.mStartOffset, 36u)
      << "mStartOffset should be the smallest offset";
  EXPECT_EQ(data.mRemovedEndOffset, 48u)
      << "mRemovedEndOffset should be the the first end of removed text";
  EXPECT_EQ(data.mAddedEndOffset, 57u )
      << "mAddedEndOffset should be the first end of added text with added "
         "text length by the new change";
}

TEST(IMENotificationTextChangeDataTest,
     OnReplacingTextStartingFromMiddleOfReplacedText2)
{
  TextChangeData data;
  
  data.MergeWith(TextChangeData(32, 48, 53, false, false));
  
  data.MergeWith(TextChangeData(43, 50, 52, false, false));
  EXPECT_EQ(data.mStartOffset, 32u)
      << "mStartOffset should be the smallest offset";
  EXPECT_EQ(data.mRemovedEndOffset, 48u)
      << "mRemovedEndOffset should be the the last end of removed text without "
         "already added text length";
  EXPECT_EQ(data.mAddedEndOffset, 55u )
      << "mAddedEndOffset should be the first end of added text with added "
         "text length by the new change";
}

TEST(IMENotificationTextChangeDataTest,
     OnReplacingTextStartingFromMiddleOfReplacedText3)
{
  TextChangeData data;
  
  data.MergeWith(TextChangeData(36, 48, 50, false, false));
  
  data.MergeWith(TextChangeData(37, 49, 47, false, false));
  EXPECT_EQ(data.mStartOffset, 36u)
      << "mStartOffset should be the smallest offset";
  EXPECT_EQ(data.mRemovedEndOffset, 48u)
      << "mRemovedEndOffset should be the the first end of removed "
         "text";
  EXPECT_EQ(data.mAddedEndOffset, 48u )
      << "mAddedEndOffset should be the first end of added text without "
         "removed text length by the new change";
}

TEST(IMENotificationTextChangeDataTest,
     OnReplacingTextStartingFromMiddleOfReplacedText4)
{
  TextChangeData data;
  
  data.MergeWith(TextChangeData(32, 48, 53, false, false));
  
  data.MergeWith(TextChangeData(43, 50, 47, false, false));
  EXPECT_EQ(data.mStartOffset, 32u)
      << "mStartOffset should be the smallest offset";
  EXPECT_EQ(data.mRemovedEndOffset, 48u)
      << "mRemovedEndOffset should be the the last end of removed text without "
         "already added text length";
  EXPECT_EQ(data.mAddedEndOffset, 50u )
      << "mAddedEndOffset should be the first end of added text without "
         "removed text length by the new change";
}





TEST(IMENotificationTextChangeDataTest,
     OnReplacingTextContainingAllInsertedText)
{
  TextChangeData data;
  
  data.MergeWith(TextChangeData(50, 50, 55, false, false));
  
  data.MergeWith(TextChangeData(44, 66, 68, false, false));
  EXPECT_EQ(data.mStartOffset, 44u)
      << "mStartOffset should be the smallest offset";
  EXPECT_EQ(data.mRemovedEndOffset, 61u )
      << "mRemovedEndOffset should be the the last end of removed text without "
         "already added text length";
  EXPECT_EQ(data.mAddedEndOffset, 68u)
      << "mAddedEndOffset should be the last end of added text";
}

TEST(IMENotificationTextChangeDataTest,
     OnReplacingTextContainingRemovedTextPosition)
{
  TextChangeData data;
  
  data.MergeWith(TextChangeData(50, 62, 50, false, false));
  
  data.MergeWith(TextChangeData(44, 66, 68, false, false));
  EXPECT_EQ(data.mStartOffset, 44u)
      << "mStartOffset should be the smallest offset";
  EXPECT_EQ(data.mRemovedEndOffset, 78u )
      << "mRemovedEndOffset should be the the last end of removed text without "
         "already removed text length";
  EXPECT_EQ(data.mAddedEndOffset, 68u)
      << "mAddedEndOffset should be the last end of added text";
}

TEST(IMENotificationTextChangeDataTest,
     OnReplacingTextContainingAllReplacedText1)
{
  TextChangeData data;
  
  data.MergeWith(TextChangeData(50, 62, 60, false, false));
  
  data.MergeWith(TextChangeData(49, 128, 130, false, false));
  EXPECT_EQ(data.mStartOffset, 49u)
      << "mStartOffset should be the smallest offset";
  EXPECT_EQ(data.mRemovedEndOffset, 130u )
      << "mRemovedEndOffset should be the the last end of removed text without "
         "already removed text length";
  EXPECT_EQ(data.mAddedEndOffset, 130u)
      << "mAddedEndOffset should be the last end of added text";
}

TEST(IMENotificationTextChangeDataTest,
     OnReplacingTextContainingAllReplacedText2)
{
  TextChangeData data;
  
  data.MergeWith(TextChangeData(50, 61, 73, false, false));
  
  data.MergeWith(TextChangeData(44, 100, 50, false, false));
  EXPECT_EQ(data.mStartOffset, 44u)
      << "mStartOffset should be the smallest offset";
  EXPECT_EQ(data.mRemovedEndOffset, 88u )
      << "mRemovedEndOffset should be the the last end of removed text with "
         "already added text length";
  EXPECT_EQ(data.mAddedEndOffset, 50u)
      << "mAddedEndOffset should be the last end of added text";
}





TEST(IMENotificationTextChangeDataTest, OnReplacingTextEndingInInsertedText)
{
  TextChangeData data;
  
  data.MergeWith(TextChangeData(50, 50, 55, false, false));
  
  data.MergeWith(TextChangeData(48, 52, 49, false, false));
  EXPECT_EQ(data.mStartOffset, 48u)
      << "mStartOffset should be the smallest offset";
  EXPECT_EQ(data.mRemovedEndOffset, 50u)
      << "mRemovedEndOffset should be the the first end of removed text";
  EXPECT_EQ(data.mAddedEndOffset, 52u )
      << "mAddedEndOffset should be the first end of added text with added "
         "text length by the new change";
}

TEST(IMENotificationTextChangeDataTest, OnReplacingTextEndingInReplacedText1)
{
  TextChangeData data;
  
  data.MergeWith(TextChangeData(50, 60, 58, false, false));
  
  data.MergeWith(TextChangeData(43, 50, 48, false, false));
  EXPECT_EQ(data.mStartOffset, 43u)
      << "mStartOffset should be the smallest offset";
  EXPECT_EQ(data.mRemovedEndOffset, 60u)
      << "mRemovedEndOffset should be the the first end of removed text";
  EXPECT_EQ(data.mAddedEndOffset, 56u )
      << "mAddedEndOffset should be the first end of added text without "
         "removed text length by the new change";
}

TEST(IMENotificationTextChangeDataTest, OnReplacingTextEndingInReplacedText2)
{
  TextChangeData data;
  
  data.MergeWith(TextChangeData(50, 60, 68, false, false));
  
  data.MergeWith(TextChangeData(43, 55, 53, false, false));
  EXPECT_EQ(data.mStartOffset, 43u)
      << "mStartOffset should be the smallest offset";
  EXPECT_EQ(data.mRemovedEndOffset, 60u)
      << "mRemovedEndOffset should be the the first end of removed text";
  EXPECT_EQ(data.mAddedEndOffset, 66u )
      << "mAddedEndOffset should be the first end of added text without "
         "removed text length by the new change";
}

TEST(IMENotificationTextChangeDataTest, OnReplacingTextEndingInReplacedText3)
{
  TextChangeData data;
  
  data.MergeWith(TextChangeData(50, 60, 58, false, false));
  
  data.MergeWith(TextChangeData(43, 50, 128, false, false));
  EXPECT_EQ(data.mStartOffset, 43u)
      << "mStartOffset should be the smallest offset";
  EXPECT_EQ(data.mRemovedEndOffset, 60u)
      << "mRemovedEndOffset should be the the first end of removed text";
  EXPECT_EQ(data.mAddedEndOffset, 136u )
      << "mAddedEndOffset should be the first end of added text with added "
         "text length by the new change";
}

TEST(IMENotificationTextChangeDataTest, OnReplacingTextEndingInReplacedText4)
{
  TextChangeData data;
  
  data.MergeWith(TextChangeData(50, 60, 68, false, false));
  
  data.MergeWith(TextChangeData(43, 55, 65, false, false));
  EXPECT_EQ(data.mStartOffset, 43u)
      << "mStartOffset should be the smallest offset";
  EXPECT_EQ(data.mRemovedEndOffset, 60u)
      << "mRemovedEndOffset should be the the first end of removed text";
  EXPECT_EQ(data.mAddedEndOffset, 78u )
      << "mAddedEndOffset should be the first end of added text with added "
         "text length by the new change";
}





TEST(IMENotificationTextChangeDataTest, OnInsertingTextBeforeInsertedText)
{
  TextChangeData data;
  
  data.MergeWith(TextChangeData(30, 30, 45, false, false));
  
  data.MergeWith(TextChangeData(10, 10, 20, false, false));
  EXPECT_EQ(data.mStartOffset, 10u)
      << "mStartOffset should be the smallest offset";
  EXPECT_EQ(data.mRemovedEndOffset, 30u)
      << "mRemovedEndOffset should be the the largest end of removed text";
  EXPECT_EQ(data.mAddedEndOffset, 55u )
      << "mAddedEndOffset should be the first end of added text with added "
         "text length by the new change";
}

TEST(IMENotificationTextChangeDataTest, OnRemovingTextBeforeRemovedPosition)
{
  TextChangeData data;
  
  data.MergeWith(TextChangeData(30, 35, 30, false, false));
  
  data.MergeWith(TextChangeData(10, 25, 10, false, false));
  EXPECT_EQ(data.mStartOffset, 10u)
      << "mStartOffset should be the smallest offset";
  EXPECT_EQ(data.mRemovedEndOffset, 35u)
      << "mRemovedEndOffset should be the the largest end of removed text";
  EXPECT_EQ(data.mAddedEndOffset, 15u )
      << "mAddedEndOffset should be the first end of added text with removed "
         "text length by the new change";
}

TEST(IMENotificationTextChangeDataTest, OnReplacingTextBeforeReplacedText1)
{
  TextChangeData data;
  
  data.MergeWith(TextChangeData(50, 65, 70, false, false));
  
  data.MergeWith(TextChangeData(13, 24, 15, false, false));
  EXPECT_EQ(data.mStartOffset, 13u)
      << "mStartOffset should be the smallest offset";
  EXPECT_EQ(data.mRemovedEndOffset, 65u)
      << "mRemovedEndOffset should be the the largest end of removed text";
  EXPECT_EQ(data.mAddedEndOffset, 61u )
      << "mAddedEndOffset should be the first end of added text without "
         "removed text length by the new change";
}

TEST(IMENotificationTextChangeDataTest, OnReplacingTextBeforeReplacedText2)
{
  TextChangeData data;
  
  data.MergeWith(TextChangeData(50, 65, 70, false, false));
  
  data.MergeWith(TextChangeData(13, 24, 36, false, false));
  EXPECT_EQ(data.mStartOffset, 13u)
      << "mStartOffset should be the smallest offset";
  EXPECT_EQ(data.mRemovedEndOffset, 65u)
      << "mRemovedEndOffset should be the the largest end of removed text";
  EXPECT_EQ(data.mAddedEndOffset, 82u )
      << "mAddedEndOffset should be the first end of added text without "
         "removed text length by the new change";
}

}  
