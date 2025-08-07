# ISO 8583

Financial transaction card originated interchange messaging.

### Specification

Part 1: Messages, data elements, code values;
Part 2: Application and registration procedures for Institution Identification Codes (IIC)
Part 3: Maintenance procedures for the aformentioned messages, data elements and code values.

Cardholder-originated transactions include purchase, withdrawal, deposit, refund, reversal, balance inquiry, payments and inter-account transfers.

### Message Format

- Message type indicator (MTI);
- One or more bitmaps, indicating which data elements are present;
- Data elements.

### MTI

The message type indicator is a four-digit numeric field indicating the function of the message.

- Version
- Class
- Function
- Origin

#### Version

Code | Version
-|-
0xxx   | 1987
1xxx   | 1993
2xxx   | 2003
3-7xxx | Reserved by ISO
8xxx   | National use
9xxx   | Private use

#### Class

Code | Class
-|-
x0xx | Reserved
x1xx | Authorization
x2xx | Financial
x3xx | File actions
x4xx | Reversal and charge-back
x5xx | Reconciliation
x6xx | Administrative
x7xx | Fee collection
x8xx | Network management
x9xx | Reserved

#### Function

Code | Function
-|-
xx0x   | Request
xx1x   | Request Response
xx2x   | Advice
xx3x   | Advice Response
xx4x   | Notification
xx5x   | Notification acknowledgement
xx6x   | Instruction
xx7x   | Instruction acknowledgement
xx8-9x | Reserved

#### Origin

Code | Function
-|-
xxx0   | Acquirer
xxx1   | Acquirer repeat
xxx2   | Issuer
xxx3   | Issuer repeat
xxx4   | Other
xxx5-7 | Reserved

### Bitmap

Is a field within a message, which indicates whether other data elements or data element subfields are present elsewhere in the message.

The bitmap may be represented as 8 bytes of binary data or as 16 hexadecimal chars in ASCII or EBCDIC.

A message contains at least one bitmap (payload).

nth bit | 0 | 10 | 20 | 30 | 40 | 50 | 60
|-|-|-|-|-|-|-|-
nth bit | 1234567890 | 1234567890 | 1234567890 | 1234567890 | 1234567890 | 1234567890 | 1234
Bitmap | 0111000000 | 0100000000 | 0000000100 | 0100000010 | 1100000001 | 0010000000 | 0100

Present fields: 2, 3, 4, 12, 28, 32, 39, 41, 42, 50, 53, 62

### Fields

#### Content type

Abbreviation | Meaning
-|-
a | Alpha, including blanks
n | Numeric values only
x+n | Numeric (amount) values, where the first byte is either 'C' to indicate a positive or Credit value, or 'D' to indicate a negative or Debit value, followed by the numeric value (using n digits)
s | Special characters only
an | Alphanumeric
as | Alpha & special characters only
ns | Numeric and special characters only
ans | Alphabetic, numeric and special characters.
anp | Alphabetic, numeric and pad characters.
b | Binary data
p | Pad character, space
z | Tracks 2 and 3 code set as defined in ISO/IEC 7813 and ISO/IEC 4909 respectively
. or .. or ... | variable field length indicator, each . indicating a digit.
x or xx or xxx | fixed length of field, or maximum length in the case of variable length fields.

#### Length type

Type | Meaning
-|-
Fixed | no field length used
LLVAR or (..xx) | Where 0 < LL < 100, means two leading digits LL specify the field length of field VAR
LLLVAR or (...xxx) | Where 0 < LLL < 1000, means three leading digits LLL specify the field length of field VAR
LL and LLL are hex or ASCII. A VAR field can be compressed or ASCII depending on the data element type. | LL can be one or two bytes. For example, if compressed as one hex byte, '27x means there are 27 VAR bytes to follow. If ASCII, the two bytes '32x, '37x mean there are 27 bytes to follow. Three-digit field length LLL uses two bytes with a leading '0' nibble if compressed, or three bytes if ASCII. The format of a VAR data element depends on the data element type. If numeric it will be compressed, e.g. 87456 will be represented by three hex bytes '087456x. If ASCII then one byte for each digit or character is used, e.g. '38x, '37x, '34x, '35x, '36x.

### Field Table

Data field | Type | Usage
-|-|-
1 | b 16 | Bitmap
2 | n..19 | Primary account number (PAN)
3 | n 6 | Processing Code
4 | n 12 | Amount Transaction
5 | n 12 | Amount, settlement
6 | n 12 | Amount, cardholder billing
7 | n 10 | Transmission date & time
8 | n 8 | Amount, cardholder billing fee
9 | n 8 | Conversion rate, settlement
10 | n 8 | Conversion rate, cardholder billing
11 | n 6 | System trace audit number (STAN)
12 | n 6 | Local transaction time (hhmmss)
13 | n 4 | Local transaction date (MMDD)
14 | n 4 | Expiration date (YYMM)
15 | n 4 | Settlement date
16 | n 4 | Currency conversion date
17 | n 4 | Capture date
18 | n 4 | Merchant type, or merchant category code
19 | n 3 | Acquiring institution (country code)
20 | n 3 | PAN extended (country code)
21 | n 3 | Forwarding institution (country code)
22 | n 3 | Point of service entry mode
23 | n 3 | Application PAN sequence number
24 | n 3 | Function code (ISO 8583:1993), or network international identifier (NII)
25 | n 2 | Point of service condition code
26 | n 2 | Point of service capture code
27 | n 1 | Authorizing identification response length
28 | x+n 8 | Amount, transaction fee
29 | x+n 8 | Amount, settlement fee
30 | x+n 8 | Amount, transaction processing fee
31 | x+n 8 | Amount, settlement processing fee
32 | n ..11 | Acquiring institution identification code
33 | n ..11 | Forwarding institution identification code
34 | ns ..28 | Primary account number, extended
35 | z ..37 | Track 2 data
36 | n ...104 | Track 3 data
37 | an 12 | Retrieval reference number
38 | an 6 | Authorization identification response
39 | an 2 | Response code
40 | an 3 | Service restriction code
41 | ans 8 | Card acceptor terminal identification
42 | ans 15 | Card acceptor identification code
43 | ans 40 | Card acceptor name/location (1–25 card acceptor name or automated teller machine (ATM) location, 26-38 city name, 39-40 country code)
44 | an ..25 | Additional response data
45 | an ..76 | Track 1 data
46 | an ...999 | Additional data (ISO)
47 | an ...999 | Additional data (national)
48 | an ...999 | Additional data (private)
49 | a or n 3 | Currency code, transaction
50 | a or n 3 | Currency code, settlement
51 | a or n 3 | Currency code, cardholder billing
52 | b 64 | Personal identification number data
53 | n 16 | Security related control information
54 | an ...120 | Additional amounts
55 | ans ...999 | ICC data – EMV having multiple tags
56 | ans ...999 | Reserved (ISO)
57 | ans ...999 | Reserved (national)
58 | ans ...999
59 | ans ...999
60 | ans ...999 | Reserved (national) (e.g. settlement request: batch number, advice transactions: original transaction amount, batch upload: original MTI plus original RRN plus original STAN, etc.)
61 | ans ...999 | Reserved (private) (e.g. CVV2/service code   transactions)
62 | ans ...999 | Reserved (private) (e.g. transactions: invoice number, key exchange transactions: TPK key, etc.)
63 | ans ...999 | Reserved (private)
64 | b 64 | Message authentication code (MAC)
65 | b 1 | Extended bitmap indicator
66 | n 1 | Settlement code
67 | n 2 | Extended payment code
68 | n 3 | Receiving institution country code
69 | n 3 | Settlement institution country code
70 | n 3 | Network management information code
71 | n 4 | Message number
72 | n 4 | Last message's number
73 | n 6 | Action date (YYMMDD)
74 | n 10 | Number of credits
75 | n 10 | Credits, reversal number
76 | n 10 | Number of debits
77 | n 10 | Debits, reversal number
78 | n 10 | Transfer number
79 | n 10 | Transfer, reversal number
80 | n 10 | Number of inquiries
81 | n 10 | Number of authorizations
82 | n 12 | Credits, processing fee amount
83 | n 12 | Credits, transaction fee amount
84 | n 12 | Debits, processing fee amount
85 | n 12 | Debits, transaction fee amount
86 | n 16 | Total amount of credits
87 | n 16 | Credits, reversal amount
88 | n 16 | Total amount of debits
89 | n 16 | Debits, reversal amount
90 | n 42 | Original data elements
91 | an 1 | File update code
92 | an 2 | File security code
93 | an 5 | Response indicator
94 | an 7 | Service indicator
95 | an 42 | Replacement amounts
96 | b 64 | Message security code
97 | x+n 16 | Net settlement amount
98 | ans 25 | Payee
99 | n ..11 | Settlement institution identification code
100 | n ..11 | Receiving institution identification code
101 | ans ..17 | File name
102 | ans ..28 | Account identification 1
103 | ans ..28 | Account identification 2
104 | ans ...100 | Transaction description
105 | ans ...999 | Reserved for ISO use
106 | ans ...999
107 | ans ...999
108 | ans ...999
109 | ans ...999
110 | ans ...999
111 | ans ...999
112 | ans ...999 | Reserved for national use
113 | ans ...999
114 | ans ...999
115 | ans ...999
116 | ans ...999
117 | ans ...999
118 | ans ...999
119 | ans ...999
120 | ans ...999 | Reserved for private use
121 | ans ...999
122 | ans ...999
123 | ans ...999
124 | ans ...999
125 | ans ...999
126 | ans ...999
127 | ans ...999
128 | b 64 | Message authentication code

#### Processing code

Transaction | Message type | Processing code
-|-|-
Authorization | 0100 | 00 a0 0x
Balance inquiry | 0100 | 31 a0 0x
Sale | 0200 | 00 a0 0x
Cash | 0200 | 01 a0 0x
Credit Voucher | 0200 | 20 a0 0x
Void | 0200 | 02 a0 0x
Mobile topup | 57 a0 0x

#### Response codes

Code | Meaning
-|-
00 | Success
01 | Refer to issuer
02 | Refer to issuer (special condition)
03 | Invalid merchant
04 | Pick up card (no fraud)
05 | Do not honor
06 | Error
07 | Pick up card (fraud)
10 | Partial approval
12 | Invalid transaction
13 | Invalid amount
14 | Invalid account number
15 | No such issuer
19 | Re-enter transaction
21 | No action taken
25 | Unable to locate record in file
28 | File temporarily not available for update or injury
41 | Lost card, pick up
43 | Stolen card, pick up
51 | Insufficient funds
52 | No checking account
53 | No savings account
54 | Expired card
55 | Incorrect PIN
57 | Transaction not permitted—card
58 | Transaction not permitted—terminal
59 | Suspected fraud
61 | Exceeds approval amount limit
62 | Invalid/restricted service code
63 | Security violation
64 | Transaction does not fulfill AML requirement
65 | Exceeds withdrawal limit
70 | PIN data required
75 | Allowable number of PIN entry tries exceeded
76 | Unsolicited reversal
78 | Blocked, first use
79 | Already reversed
82 | Negative CAM, dCVV, iCVV, or CVV results
85 | No reason to decline
86 | Cannot verify PIN
91 | Issuer or switch unavailable
92 | Unable to route transaction
93 | Transaction can’t be completed—violation of law
96 | System error
97 | Invalid CVV
1A | Additional customer authentication required
R0 | Recurring charge stopped at customer request
R1 | Recurring charge stopped at customer request

## Point of service entry modes (**Field 22**)

Defines what conditions the card has been read under, which type of authentication has been made, and depending on the version of the specification, what the capabilities of the terminal are.

#### 2003 version

16 binary chars split into four parts:

1. Card reading method used
2. Cardholder verification method used
3. POS environment
4. Security characteristics

#### 1993 version

12-char field consisting of 5 parts:

1. Terminal input capabilities (**first 3 chars**)
    - Card Data Input Capability
    - Cardholder Authentication Capability
    - Card capture capability

2. The operating environment (**4th to 6th**)
    - Operating Environment / Terminal placement
    - Cardholder Present indicator
    - Card Present indicator

3. Authentication and verification done (**7th to 9th**)
    - Card Data Input Method
    - Cardholder Verification Method
    - Cardholder Authentication Entity

4. The terminal's output capabilities (**10th and 11th**)
    - Card data output capability
    - Terminal output capability

5. PIN capture capability (12th)

#### 1987 version

3 characters in 2 parts:

1. The first two - PAN entry mode;
2. The third - PAN capability;

#### Entry modes

PAN Entry Mode | Meaning
-|-
00 | Unknown
01 | Manual
02 | Magnetic stripe
03 | Bar code
04 | OCR
05 | Integrated circuit card (ICC). CVV can be checked.
07 | Auto entry via contactless EMV.
10 | Merchant has Cardholder Credentials on File.
80 | Fallback from integrated circuit card (ICC) to magnetic stripe
90 | Magnetic stripe as read from track 2. CVV can be checked.
91 | Auto entry via contactless magnetic stripe
95 | Integrated circuit card (ICC). CVV may not be checked.
99 | Same as original transaction.

#### Entry capabilities

PIN Entry Capability | Meaning
-|-
0 | Unknown
1 | Terminal can accept PINs
2 | Terminal cannot accept PINs
3 | mPOS software-based PIN-entry capability
8 | Terminal has PIN-entry capability but the PIN pad is not currently operative
