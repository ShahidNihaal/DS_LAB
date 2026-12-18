int timeRequiredToBuy(int* tickets, int ticketsSize, int k) {
    int total = 0;
    for (int i = 0; i < ticketsSize; i++) {
        if (i <= k)
            total += tickets[i] < tickets[k] ? tickets[i] : tickets[k];
        else
            total += tickets[i] < tickets[k] - 1 ? tickets[i] : tickets[k] - 1;
    }
    return total;
}
