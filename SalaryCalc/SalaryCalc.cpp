#include <iostream>
#include <vector>
#include <iomanip>
using namespace std;

//struct TaxBracket {
//    double minIncome;      // 下限（不含）
//    double maxIncome;      // 上限（含），-1表示无上限
//    double rate;           // 税率
//    double quickDeduction; // 速算扣除数
//};
//
//// 个税税率表（年度综合所得）
//vector<TaxBracket> taxTable = {
//    {0,       36000,   0.03,   0},
//    {36000,   144000,  0.10,   2520},
//    {144000,  300000,  0.20,   16920},
//    {300000,  420000,  0.25,   31920},
//    {420000,  660000,  0.30,   52920},
//    {660000,  960000,  0.35,   85920},
//    {960000,  -1,      0.45,   181920}
//};
//
//// 计算个税
//double calculateTax(double cumulativeTaxableIncome)
//{
//    if (cumulativeTaxableIncome <= 0)
//        return 0;
//
//    for (const auto& bracket : taxTable)
//    {
//        if ((cumulativeTaxableIncome > bracket.minIncome) &&
//            (bracket.maxIncome == -1 || cumulativeTaxableIncome <= bracket.maxIncome))
//        {
//            return cumulativeTaxableIncome * bracket.rate - bracket.quickDeduction;
//        }
//    }
//    return 0;
//}
//
//int main()
//{
//    double monthlyIncome;
//    double baseFirstHalf, rateFirstHalf;
//    double baseSecondHalf, rateSecondHalf;
//
//    cout << "请输入每月税前收入: ";
//    cin >> monthlyIncome;
//
//    cout << "请输入前半年社保公积金缴纳基数: ";
//    cin >> baseFirstHalf;
//    cout << "请输入前半年缴纳比例(如0.22表示22%): ";
//    cin >> rateFirstHalf;
//
//    cout << "请输入后半年社保公积金缴纳基数: ";
//    cin >> baseSecondHalf;
//    cout << "请输入后半年缴纳比例(如0.22表示22%): ";
//    cin >> rateSecondHalf;
//
//    // 基本减除费用
//    const double basicDeduction = 60000;
//
//    // 租房专项附加扣除
//    const double rentDeduction = 1500 * 12;
//
//    // 累积应纳税所得额
//    double cumulativeTaxableIncome = 0;
//    double cumulativeTax = 0;
//
//    // 逐月计算
//    cout << fixed << setprecision(2);
//    cout << "\n===== 逐月计算结果 =====\n";
//    cout << "月份\t税前收入\t五险一金\t应纳税所得额\t个税金额\t税后收入\n";
//
//    for (int month = 1; month <= 12; ++month)
//    {
//        // 根据月份选择基数和比例
//        double base = (month <= 6) ? baseFirstHalf : baseSecondHalf;
//        double rate = (month <= 6) ? rateFirstHalf : rateSecondHalf;
//
//        // 每月五险一金个人缴纳
//        double social = base * rate;
//
//        // 每月应纳税所得额
//        double taxableIncome = monthlyIncome - social
//            - basicDeduction / 12  // 每月减除
//            - rentDeduction / 12;  // 每月减除
//
//        if (taxableIncome < 0)
//            taxableIncome = 0;
//
//        // 累加应纳税所得额
//        cumulativeTaxableIncome += taxableIncome;
//
//        // 累加个税
//        cumulativeTax = calculateTax(cumulativeTaxableIncome);
//
//        // 税后收入
//        double afterTaxIncome = monthlyIncome - social - (cumulativeTax / 12); // 每月的个税平均
//
//        // 输出每月的计算结果
//        cout << month << "月\t" << monthlyIncome << "\t" << social << "\t" << cumulativeTaxableIncome
//            << "\t" << cumulativeTax << "\t" << afterTaxIncome << endl;
//    }
//
//    return 0;
//}



#include <iostream>
#include <vector>
#include <iomanip>
using namespace std;

struct TaxBracket {
    double minIncome;
    double maxIncome;
    double rate;
    double quickDeduction;
};

vector<TaxBracket> taxTable = {
    {0,       36000,   0.03,   0},
    {36000,   144000,  0.10,   2520},
    {144000,  300000,  0.20,   16920},
    {300000,  420000,  0.25,   31920},
    {420000,  660000,  0.30,   52920},
    {660000,  960000,  0.35,   85920},
    {960000,  -1,      0.45,   181920}
};

double calculateTax(double cumulativeIncome)
{
    if (cumulativeIncome <= 0)
        return 0;

    for (const auto& bracket : taxTable)
    {
        if (cumulativeIncome > bracket.minIncome &&
            (bracket.maxIncome == -1 || cumulativeIncome <= bracket.maxIncome))
        {
            return cumulativeIncome * bracket.rate - bracket.quickDeduction;
        }
    }
    return 0;
}

int main()
{
    double monthlyIncome;
    double baseFirstHalf, rateFirstHalf;
    double baseSecondHalf, rateSecondHalf;

    cout << "请输入每月税前收入: ";
    cin >> monthlyIncome;

    cout << "请输入前半年社保公积金缴纳基数: ";
    cin >> baseFirstHalf;
    cout << "请输入前半年缴纳比例(如0.22表示22%): ";
    cin >> rateFirstHalf;

    cout << "请输入后半年社保公积金缴纳基数: ";
    cin >> baseSecondHalf;
    cout << "请输入后半年缴纳比例(如0.22表示22%): ";
    cin >> rateSecondHalf;

    const double basicDeduction = 60000;
    const double rentDeduction = 1500 * 12;

    double cumulativeTaxableIncome = 0; // 累计应纳税所得额
    double cumulativeTax = 0;           // 累计应缴税额
    double lastMonthTax = 0;            // 上月累计税

    cout << fixed << setprecision(2);
    cout << "\n===== 逐月计算结果 =====\n";
    cout << "月份\t税前收入\t五险一金\t累计应纳税所得额\t应纳税总额\t本月个税\t税后收入\n";

    for (int month = 1; month <= 12; ++month)
    {
        double base = (month <= 6) ? baseFirstHalf : baseSecondHalf;
        double rate = (month <= 6) ? rateFirstHalf : rateSecondHalf;

        double social = base * rate;

        double taxableIncome = monthlyIncome - social
            - basicDeduction / 12
            - rentDeduction / 12;

        if (taxableIncome < 0)
            taxableIncome = 0;

        cumulativeTaxableIncome += taxableIncome;

        cumulativeTax = calculateTax(cumulativeTaxableIncome);

        // ⭐ 本月个税 = 累计税 - 上月累计税
        double thisMonthTax = cumulativeTax - lastMonthTax;

        double afterTaxIncome = monthlyIncome - social - thisMonthTax;

        cout << month << "月\t"
            << monthlyIncome << "\t"
            << social << "\t"
            << cumulativeTaxableIncome << "\t"
            << cumulativeTax << "\t"
            << thisMonthTax << "\t"
            << afterTaxIncome << endl;

        lastMonthTax = cumulativeTax;
    }

    return 0;
}