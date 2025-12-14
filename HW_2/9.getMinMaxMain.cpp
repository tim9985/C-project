// int main() {
//   const int SIZE = 5, ASCENDING = 1, DESCENDING = 2;
//   int cnt, arr1[SIZE], arr2[SIZE], min = 0, max = 0;
//   cin >> cnt;
//   for (int i = 0; i < cnt; ++i) {
//     if (readArray(arr1, SIZE, ASCENDING) && readArray(arr2, SIZE, DESCENDING))
//       if (getMinMax(arr1, arr2, SIZE, min, max))
//         cout << "Min :" << min << ", Max :" << max <<"\n";
//       else
//         cout << "두 배열의 모든 값이 동일함, min : " << min << "\n";
//   }
//   return 0;
// }