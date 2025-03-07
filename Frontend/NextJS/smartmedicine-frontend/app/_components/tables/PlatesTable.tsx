"use client";

export const PlatesTable = (props: { plates: Plate[] }) => {
    const rows = props.plates.map((plate) => (
        <tr
            className="hover cursor-pointer"
            key={plate.id}
            onClick={() => {
                location.href = `/plates/${plate.id}`;
            }}
        >
            <td className="font-semibold">{plate.name}</td>
            <td>{plate.imei}</td>
            <td>{plate.description}</td>
        </tr>
    ));

    return (
        <table className="table">
            <thead>
                <tr>
                    <th>Name</th>
                    <th>IMEI</th>
                    <th>Description</th>
                </tr>
            </thead>
            <tbody>{rows}</tbody>
        </table>
    );
};
