"use client";

export const PlateGroupsTable = (props: { plateGroups: PlateGroup[] }) => {
    const rows = props.plateGroups.map((plateGroup) => (
        <tr
            className="hover cursor-pointer"
            key={plateGroup.id}
            onClick={() => {
                location.href = `/plategroups/${plateGroup.id}`;
            }}
        >
            <td className="font-semibold">{plateGroup.name}</td>
            <td>{plateGroup.description}</td>
        </tr>
    ));

    return (
        <table className="table">
            <thead>
                <tr>
                    <th>Name</th>
                    <th>Description</th>
                </tr>
            </thead>
            <tbody>{rows}</tbody>
        </table>
    );
};
