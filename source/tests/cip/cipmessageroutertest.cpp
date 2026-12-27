/*******************************************************************************
 * Tests for the decoding of message router requests
 ******************************************************************************/

#include <CppUTest/TestHarness.h>
#include <stdint.h>
#include <string.h>

extern "C" {

#include "cipcommon.h"
#include "ciperror.h"
#include "cipmessagerouter.h"

}

TEST_GROUP(CipMessageRouter) {

  CipMessageRouterResponse response;

  void setup() {
    memset(&response, 0, sizeof(response) );
  }

  CipError Notify(EipUint8 *data, int length) {
    NotifyMessageRouter(data, length, &response, NULL, 0);
    return (CipError) response.general_status;
  }

};

TEST(CipMessageRouter, MessageWithoutPathSize) {
  EipUint8 data[] = { 0x0E, 0x00 };
  LONGS_EQUAL(kCipErrorNotEnoughData, Notify(data, -2) );
  LONGS_EQUAL(kCipErrorNotEnoughData, Notify(data, 0) );
  LONGS_EQUAL(kCipErrorNotEnoughData, Notify(data, 1) );
}

TEST(CipMessageRouter, PathLongerThanMessage) {
  EipUint8 data[] = { 0x0E, 0x7F, 0x20, 0x01 };
  LONGS_EQUAL(kCipErrorPathSizeInvalid, Notify(data, sizeof(data) ) );
}

TEST(CipMessageRouter, SixteenBitSegmentExceedsPathSize) {
  EipUint8 data[] = { 0x0E, 0x01, 0x21, 0x00, 0xF0, 0x00 };
  LONGS_EQUAL(kCipErrorPathSegmentError, Notify(data, sizeof(data) ) );
}

TEST(CipMessageRouter, CompletePathIsDecoded) {
  EipUint8 data[] = { 0x03, 0x21, 0x00, 0x34, 0x12, 0x24, 0x05 };
  const EipUint8 *message = data;
  size_t consumed = 0;
  CipEpath path;
  LONGS_EQUAL(kEipStatusOk, DecodePaddedEPath(&path, &message, &consumed) );
  LONGS_EQUAL(0x1234, path.class_id);
  LONGS_EQUAL(5, path.instance_number);
  LONGS_EQUAL(sizeof(data), consumed);
}
